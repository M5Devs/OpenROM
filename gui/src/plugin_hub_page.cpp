#include "plugin_hub_page.h"

#include "plugin_action_panel.h"
#include "openrom.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDesktopServices>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QFrame>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLayout>
#include <QLineEdit>
#include <QListWidget>
#include <QLocale>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSaveFile>
#include <QScrollArea>
#include <QStandardPaths>
#include <QTabWidget>
#include <QTemporaryFile>
#include <QTextBrowser>
#include <QThread>
#include <QTimer>
#include <QToolButton>
#include <QUrl>
#include <QVBoxLayout>

#include <algorithm>
#include <memory>

namespace {
QString text(const char* source) {
  return QCoreApplication::translate("OpenROM", source);
}

class FlowLayout : public QLayout {
 public:
  explicit FlowLayout(QWidget* parent = nullptr, int margin = 0,
                      int horizontalSpacing = 12, int verticalSpacing = 12)
      : QLayout(parent),
        m_horizontalSpacing(horizontalSpacing),
        m_verticalSpacing(verticalSpacing) {
    setContentsMargins(margin, margin, margin, margin);
  }
  ~FlowLayout() override {
    while (QLayoutItem* item = takeAt(0)) delete item;
  }

  void addItem(QLayoutItem* item) override { m_items.append(item); }
  int count() const override { return m_items.size(); }
  QLayoutItem* itemAt(int index) const override { return m_items.value(index); }
  QLayoutItem* takeAt(int index) override {
    return index >= 0 && index < m_items.size() ? m_items.takeAt(index) : nullptr;
  }
  Qt::Orientations expandingDirections() const override { return {}; }
  bool hasHeightForWidth() const override { return true; }
  int heightForWidth(int width) const override {
    return doLayout(QRect(0, 0, width, 0), true);
  }
  QSize minimumSize() const override {
    QSize size;
    for (QLayoutItem* item : m_items) size = size.expandedTo(item->minimumSize());
    return size;
  }
  QSize sizeHint() const override {
    QSize size;
    for (QLayoutItem* item : m_items) size = size.expandedTo(item->sizeHint());
    return size;
  }
  void setGeometry(const QRect& rect) override {
    QLayout::setGeometry(rect);
    doLayout(rect, false);
  }

 private:
  int doLayout(const QRect& rect, bool testOnly) const {
    int x = rect.x();
    int y = rect.y();
    int lineHeight = 0;
    for (QLayoutItem* item : m_items) {
      QSize hint = item->sizeHint().expandedTo(item->minimumSize());
      if (QWidget* widget = item->widget();
          widget && widget->hasHeightForWidth())
        hint.setHeight(qMax(hint.height(),
                            widget->heightForWidth(hint.width())));
      if (x + hint.width() > rect.right() && lineHeight > 0) {
        x = rect.x();
        y += lineHeight + m_verticalSpacing;
        lineHeight = 0;
      }
      if (!testOnly)
        item->setGeometry(QRect(QPoint(x, y), hint));
      x += hint.width() + m_horizontalSpacing;
      lineHeight = qMax(lineHeight, hint.height());
    }
    return y + lineHeight - rect.y();
  }

  QList<QLayoutItem*> m_items;
  int m_horizontalSpacing = 12;
  int m_verticalSpacing = 12;
};

QLabel* makePill(const QString& objectName, const QString& value, QWidget* parent) {
  auto* label = new QLabel(value, parent);
  label->setObjectName(objectName);
  label->setTextFormat(Qt::PlainText);
  label->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
  return label;
}

const QUrl kCatalogUrls[] = {
    QUrl(QStringLiteral("https://store.openrom.dpdns.org/api/plugins.json")),
    QUrl(QStringLiteral("https://openrom-store.pages.dev/api/plugins.json"))};

QString decodeCoreResult(char* raw) {
  if (!raw) return QStringLiteral("{\"success\":false,\"error\":\"Core returned no result.\"}");
  const QString result = QString::fromUtf8(raw);
  openrom_free_string(raw);
  return result;
}

QJsonObject parseCoreObject(const QString& raw) {
  const QJsonDocument document = QJsonDocument::fromJson(raw.toUtf8());
  return document.isObject() ? document.object() : QJsonObject();
}

class CoreJsonWorker : public QObject {
  Q_OBJECT
 public:
  std::function<char*()> task;

 signals:
  void finished(const QString& result);

 public slots:
  void run() { emit finished(decodeCoreResult(task())); }
};
}  // namespace

PluginHubPage::PluginHubPage(QString pluginsDirectory, QWidget* parent)
    : QWidget(parent),
      m_pluginsDirectory(std::move(pluginsDirectory)),
      m_network(new QNetworkAccessManager(this)) {
  buildUi();
  refreshInstalled();
  fetchCatalog();
}

PluginHubPage::~PluginHubPage() {
  if (m_catalogReply) m_catalogReply->abort();
  if (m_downloadReply) m_downloadReply->abort();
  if (m_coreThread) {
    m_coreThread->quit();
    m_coreThread->wait();
  }
  delete m_downloadHash;
}

void PluginHubPage::buildUi() {
  auto* root = new QVBoxLayout(this);
  auto* tabs = new QTabWidget(this);
  tabs->setObjectName(QStringLiteral("pluginHubTabs"));

  auto* store = new QWidget(tabs);
  auto* storeLayout = new QVBoxLayout(store);
  storeLayout->setContentsMargins(0, 10, 0, 0);
  storeLayout->setSpacing(10);
  auto* searchRow = new QHBoxLayout;
  m_search = new QLineEdit(store);
  m_search->setObjectName(QStringLiteral("pluginSearch"));
  m_search->setPlaceholderText(text("Search plugins…"));
  m_search->setClearButtonEnabled(true);
  m_search->setMinimumHeight(36);
  m_platformFilter = new QComboBox(store);
  m_platformFilter->setObjectName(QStringLiteral("pluginPlatformFilter"));
  m_platformFilter->setMinimumWidth(132);
  m_platformFilter->addItem(text("All"));
  auto* refresh = new QPushButton(text("Refresh catalogue"), store);
  refresh->setObjectName(QStringLiteral("pluginCatalogRefresh"));
  m_openWebStore = new QPushButton(text("Open Web Store"), store);
  m_openWebStore->setObjectName(QStringLiteral("pluginOpenWebStore"));
  m_openWebStore->setProperty("role", "secondary");
  searchRow->addWidget(m_search, 1);
  searchRow->addWidget(m_platformFilter);
  searchRow->addWidget(refresh);
  searchRow->addWidget(m_openWebStore);
  storeLayout->addLayout(searchRow);

  auto* categoryScroll = new QScrollArea(store);
  categoryScroll->setObjectName(QStringLiteral("pluginCategoryScroll"));
  categoryScroll->setWidgetResizable(true);
  categoryScroll->setFrameShape(QFrame::NoFrame);
  categoryScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
  categoryScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
  categoryScroll->setFixedHeight(46);
  m_categoryPillsHost = new QWidget(categoryScroll);
  m_categoryPillsHost->setObjectName(QStringLiteral("pluginCategoryPills"));
  auto* categoryLayout = new QHBoxLayout(m_categoryPillsHost);
  categoryLayout->setContentsMargins(0, 2, 0, 2);
  categoryLayout->setSpacing(6);
  categoryScroll->setWidget(m_categoryPillsHost);
  storeLayout->addWidget(categoryScroll);

  m_storeScroll = new QScrollArea(store);
  m_storeScroll->setObjectName(QStringLiteral("pluginStoreScroll"));
  m_storeScroll->setWidgetResizable(true);
  m_storeScroll->setFrameShape(QFrame::NoFrame);
  m_storeScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
  m_storeScroll->viewport()->setAutoFillBackground(false);
  m_storeGrid = new QWidget(m_storeScroll);
  m_storeGrid->setObjectName(QStringLiteral("pluginStoreGrid"));
  m_storeGrid->setAutoFillBackground(false);
  m_storeGrid->setStyleSheet(QStringLiteral("QWidget#pluginStoreGrid { background: transparent; }"));
  new FlowLayout(m_storeGrid, 0, 12, 12);
  m_storeScroll->setWidget(m_storeGrid);
  storeLayout->addWidget(m_storeScroll, 1);
  tabs->addTab(store, text("Plugin Store 🌐🛒"));

  auto* installed = new QWidget(tabs);
  auto* installedLayout = new QVBoxLayout(installed);
  auto* installedActions = new QHBoxLayout;
  auto* refreshInstalledButton =
      new QPushButton(text("Refresh catalogue"), installed);
  refreshInstalledButton->setObjectName(QStringLiteral("installedPluginRefresh"));
  m_uninstallButton = new QPushButton(text("Uninstall"), installed);
  m_uninstallButton->setObjectName(QStringLiteral("pluginUninstallButton"));
  installedActions->addWidget(refreshInstalledButton);
  installedActions->addStretch(1);
  installedActions->addWidget(m_uninstallButton);
  installedLayout->addLayout(installedActions);
  auto* installedBody = new QHBoxLayout;
  m_installedList = new QListWidget(installed);
  m_installedList->setObjectName(QStringLiteral("installedPluginList"));
  m_actionHost = new QWidget(installed);
  m_actionHost->setObjectName(QStringLiteral("pluginActionHost"));
  auto* actionLayout = new QVBoxLayout(m_actionHost);
  actionLayout->setContentsMargins(0, 0, 0, 0);
  auto* actionHint = new QLabel(text("Select an installed plugin."), m_actionHost);
  actionHint->setObjectName(QStringLiteral("mutedLabel"));
  actionHint->setAlignment(Qt::AlignCenter);
  actionLayout->addStretch(1);
  actionLayout->addWidget(actionHint);
  actionLayout->addStretch(2);
  installedBody->addWidget(m_installedList, 1);
  installedBody->addWidget(m_actionHost, 2);
  installedLayout->addLayout(installedBody, 1);
  tabs->addTab(installed, text("Installed Plugins 📦"));

  auto* builder = new QWidget(tabs);
  auto* builderLayout = new QVBoxLayout(builder);
  auto* builderForm = new QFormLayout;
  m_builderName = new QLineEdit(QStringLiteral("My Tool"), builder);
  m_builderId = new QLineEdit(QStringLiteral("my-tool"), builder);
  m_builderCategory = new QLineEdit(QStringLiteral("utility"), builder);
  m_builderPath = new QLineEdit(builder);
  auto* pathRow = new QHBoxLayout;
  pathRow->addWidget(m_builderPath, 1);
  auto* browseProject = new QPushButton(text("Open"), builder);
  pathRow->addWidget(browseProject);
  auto* pathWidget = new QWidget(builder);
  pathWidget->setLayout(pathRow);
  builderForm->addRow(text("Display Name"), m_builderName);
  builderForm->addRow(text("Plugin ID"), m_builderId);
  builderForm->addRow(text("Category"), m_builderCategory);
  builderForm->addRow(text("Select a plugin project folder"), pathWidget);
  builderLayout->addLayout(builderForm);
  auto* builderButtons = new QHBoxLayout;
  auto* initButton = new QPushButton(text("New"), builder);
  initButton->setObjectName(QStringLiteral("pluginBuilderInit"));
  auto* validateButton = new QPushButton(text("Validate"), builder);
  validateButton->setObjectName(QStringLiteral("pluginBuilderValidate"));
  auto* packButton = new QPushButton(text("Build .orplug"), builder);
  packButton->setObjectName(QStringLiteral("pluginBuilderPack"));
  builderButtons->addWidget(initButton);
  builderButtons->addWidget(validateButton);
  builderButtons->addWidget(packButton);
  builderLayout->addLayout(builderButtons);
  m_builderLog = new QPlainTextEdit(builder);
  m_builderLog->setObjectName(QStringLiteral("pluginBuilderLog"));
  m_builderLog->setReadOnly(true);
  builderLayout->addWidget(m_builderLog, 1);
  tabs->addTab(builder, text("Create / Studio 🛠️"));

  root->addWidget(tabs, 1);
  m_status = new QLabel(this);
  m_status->setObjectName(QStringLiteral("pluginHubStatus"));
  root->addWidget(m_status);

  connect(refresh, &QPushButton::clicked, this, &PluginHubPage::fetchCatalog);
  connect(m_search, &QLineEdit::textChanged, this, [this] { applyFilters(); });
  connect(m_platformFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
          this, &PluginHubPage::applyFilters);
  connect(m_openWebStore, &QPushButton::clicked, this, [] {
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://store.openrom.dpdns.org")));
  });
  connect(refreshInstalledButton, &QPushButton::clicked,
          this, [this] { refreshInstalledList(); });
  connect(m_installedList, &QListWidget::currentRowChanged, this, [this](int row) {
    while (QLayoutItem* item = m_actionHost->layout()->takeAt(0)) {
      if (QWidget* widget = item->widget()) widget->deleteLater();
      delete item;
    }
    if (row < 0 || row >= m_installedList->count()) {
      auto* hint = new QLabel(text("Select an installed plugin."), m_actionHost);
      hint->setObjectName(QStringLiteral("mutedLabel"));
      hint->setAlignment(Qt::AlignCenter);
      m_actionHost->layout()->addItem(
          new QSpacerItem(0, 0, QSizePolicy::Minimum, QSizePolicy::Expanding));
      m_actionHost->layout()->addWidget(hint);
      m_actionHost->layout()->addItem(
          new QSpacerItem(0, 0, QSizePolicy::Minimum, QSizePolicy::Expanding));
      return;
    }
    const QString id = m_installedList->item(row)->data(Qt::UserRole).toString();
    auto* panel = new PluginActionPanel(m_pluginsDirectory, id, m_actionHost);
    QString error;
    if (!panel->load(&error)) {
      delete panel;
      m_actionHost->layout()->addWidget(new QLabel(error, m_actionHost));
    } else {
      m_actionHost->layout()->addWidget(panel);
    }
  });
  connect(m_uninstallButton, &QPushButton::clicked, this, [this] {
    const int row = m_installedList->currentRow();
    if (row < 0) return;
    const QString id = m_installedList->item(row)->data(Qt::UserRole).toString();
    if (QMessageBox::question(this, QStringLiteral("Uninstall plugin"),
          QStringLiteral("Remove plugin “%1” and its installed files?").arg(id),
          QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
      return;
    runCoreJsonTask([dir = m_pluginsDirectory, id] {
      return openrom_plugin_uninstall_json(dir.toUtf8().constData(),
                                            id.toUtf8().constData());
    }, [this, id](const QString& result) {
      const QJsonObject object = parseCoreObject(result);
      if (!object.value(QStringLiteral("success")).toBool()) {
        m_status->setText(object.value(QStringLiteral("error")).toString(
            QStringLiteral("Plugin uninstall failed.")));
        return;
      }
      refreshInstalledList();
      m_status->setText(QStringLiteral("Uninstalled %1").arg(id));
    });
  });
  connect(browseProject, &QPushButton::clicked, this, [this] {
    const QString dir = QFileDialog::getExistingDirectory(this,
        QStringLiteral("Select plugin project folder"), m_builderPath->text());
    if (!dir.isEmpty()) m_builderPath->setText(dir);
  });
  connect(initButton, &QPushButton::clicked, this, [this] {
    const QString path = m_builderPath->text().trimmed();
    const QString name = m_builderName->text().trimmed();
    const QString id = m_builderId->text().trimmed();
    const QString category = m_builderCategory->text().trimmed();
    if (path.isEmpty() || name.isEmpty() || id.isEmpty() || category.isEmpty()) {
      m_builderLog->appendPlainText(QStringLiteral("Fill in the name, ID, category, and project folder."));
      return;
    }
    const QString core = QStringLiteral(OPENROM_CORE_VERSION);
    runCoreJsonTask([path, name, id, category, core] {
      return openrom_plugin_init_json(path.toUtf8().constData(),
          name.toUtf8().constData(), id.toUtf8().constData(),
          category.toUtf8().constData(), core.toUtf8().constData());
    }, [this](const QString& result) { m_builderLog->appendPlainText(result); });
  });
  connect(validateButton, &QPushButton::clicked, this, [this] {
    const QString path = m_builderPath->text().trimmed();
    const QString core = QStringLiteral(OPENROM_CORE_VERSION);
    if (path.isEmpty()) return;
    runCoreJsonTask([path, core] {
      return openrom_plugin_validate_json(path.toUtf8().constData(),
                                           core.toUtf8().constData());
    }, [this](const QString& result) { m_builderLog->appendPlainText(result); });
  });
  connect(packButton, &QPushButton::clicked, this, [this] {
    const QString path = m_builderPath->text().trimmed();
    if (path.isEmpty()) return;
    const QString output = QFileDialog::getSaveFileName(this,
        QStringLiteral("Pack plugin"), QDir(path).filePath(m_builderId->text() + ".orplug"),
        QStringLiteral("OpenROM plugin (*.orplug)"));
    if (output.isEmpty()) return;
    const QString core = QStringLiteral(OPENROM_CORE_VERSION);
    runCoreJsonTask([path, output, core] {
      return openrom_plugin_pack_json(path.toUtf8().constData(),
          output.toUtf8().constData(), core.toUtf8().constData());
    }, [this](const QString& result) { m_builderLog->appendPlainText(result); });
  });
}

void PluginHubPage::retranslateUi() {
  auto* tabs = findChild<QTabWidget*>(QStringLiteral("pluginHubTabs"));
  if (!tabs || tabs->count() < 3) return;
  tabs->setTabText(0, text("Plugin Store 🌐🛒"));
  tabs->setTabText(1, text("Installed Plugins 📦"));
  tabs->setTabText(2, text("Create / Studio 🛠️"));
  m_uninstallButton->setText(text("Uninstall"));
  m_search->setPlaceholderText(text("Search plugins…"));
  m_platformFilter->setItemText(0, text("All"));
  findChild<QPushButton*>(QStringLiteral("pluginCatalogRefresh"))
      ->setText(text("Refresh catalogue"));
  findChild<QPushButton*>(QStringLiteral("installedPluginRefresh"))
      ->setText(text("Refresh catalogue"));
  findChild<QPushButton*>(QStringLiteral("pluginBuilderInit"))->setText(text("New"));
  findChild<QPushButton*>(QStringLiteral("pluginBuilderValidate"))->setText(text("Validate"));
  findChild<QPushButton*>(QStringLiteral("pluginBuilderPack"))
      ->setText(text("Build .orplug"));
  if (m_openWebStore) m_openWebStore->setText(text("Open Web Store"));
  rebuildCategoryPills();
  applyFilters();
}

void PluginHubPage::fetchCatalog() {
  if (m_catalogReply) {
    QNetworkReply* previous = m_catalogReply;
    m_catalogReply = nullptr;
    previous->disconnect(this);
    previous->abort();
    previous->deleteLater();
  }
  m_status->setText(QStringLiteral("Loading plugin catalog…"));
  auto request = QNetworkRequest(kCatalogUrls[0]);
  request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                       QNetworkRequest::NoLessSafeRedirectPolicy);
  m_catalogReply = m_network->get(request);
  QTimer::singleShot(15000, m_catalogReply, [reply = m_catalogReply] {
    if (reply->isRunning()) reply->abort();
  });
  connect(m_catalogReply, &QNetworkReply::finished, this, [this] {
    QNetworkReply* reply = m_catalogReply;
    m_catalogReply = nullptr;
    const bool success = reply->error() == QNetworkReply::NoError;
    const QByteArray payload = success ? reply->readAll() : QByteArray();
    reply->deleteLater();
    if (success) {
      setCatalogData(payload);
      return;
    }
    auto fallback = QNetworkRequest(kCatalogUrls[1]);
    fallback.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                          QNetworkRequest::NoLessSafeRedirectPolicy);
    m_catalogReply = m_network->get(fallback);
    QTimer::singleShot(15000, m_catalogReply, [reply = m_catalogReply] {
      if (reply->isRunning()) reply->abort();
    });
    connect(m_catalogReply, &QNetworkReply::finished, this, [this] {
      QNetworkReply* fallbackReply = m_catalogReply;
      m_catalogReply = nullptr;
      const QString error = fallbackReply->errorString();
      const bool ok = fallbackReply->error() == QNetworkReply::NoError;
      const QByteArray data = ok ? fallbackReply->readAll() : QByteArray();
      fallbackReply->deleteLater();
      if (ok) setCatalogData(data);
      else m_status->setText(QStringLiteral("Plugin catalog unavailable: %1").arg(error));
    });
  });
}

void PluginHubPage::setCatalogData(const QByteArray& data) {
  QString error;
  if (!PluginStoreCatalog::parse(data, &m_catalog, &error)) {
    m_status->setText(QStringLiteral("Invalid plugin catalog: %1").arg(error));
    return;
  }
  m_categories.clear();
  QStringList platforms;
  for (const PluginStoreEntry& entry : m_catalog) {
    if (!entry.category.isEmpty()) m_categories.append(entry.category);
    platforms.append(entry.platforms);
  }
  m_categories.removeDuplicates();
  platforms.removeDuplicates();
  const QString platform = m_platformFilter->currentData().toString();
  m_platformFilter->clear();
  m_platformFilter->addItem(text("All"), QString());
  for (const QString& value : platforms) m_platformFilter->addItem(value, value);
  m_platformFilter->setCurrentIndex(qMax(0, m_platformFilter->findData(platform)));
  rebuildCategoryPills();
  applyFilters();
  m_status->setText(QStringLiteral("Loaded %1 marketplace plugins.").arg(m_catalog.size()));
  if (!m_pendingPluginId.isEmpty()) {
    const QString pending = m_pendingPluginId;
    m_pendingPluginId.clear();
    installById(pending);
  }
}

void PluginHubPage::rebuildCategoryPills() {
  if (!m_categoryPillsHost) return;
  auto* layout = qobject_cast<QHBoxLayout*>(m_categoryPillsHost->layout());
  if (!layout) return;
  while (QLayoutItem* item = layout->takeAt(0)) {
    if (QWidget* widget = item->widget()) widget->deleteLater();
    delete item;
  }
  if (m_categoryGroup) m_categoryGroup->deleteLater();
  m_categoryGroup = new QButtonGroup(this);
  m_categoryGroup->setExclusive(true);
  m_allCategoryPill = nullptr;

  const auto addPill = [&](const QString& label, const QString& value) {
    auto* pill = new QPushButton(label, m_categoryPillsHost);
    pill->setObjectName(QStringLiteral("pluginCategoryPill"));
    pill->setProperty("role", "pill");
    pill->setProperty("category", value);
    pill->setCheckable(true);
    pill->setCursor(Qt::PointingHandCursor);
    pill->setFocusPolicy(Qt::NoFocus);
    m_categoryGroup->addButton(pill);
    layout->addWidget(pill);
    if (value.isEmpty()) m_allCategoryPill = pill;
    if (value == m_category) pill->setChecked(true);
    connect(pill, &QPushButton::clicked, this, [this, value] {
      m_category = value;
      applyFilters();
    });
  };

  addPill(text("All"), QString());
  for (const QString& category : m_categories) addPill(category, category);
  if (!m_category.isEmpty() && !m_categories.contains(m_category) &&
      m_allCategoryPill)
    m_allCategoryPill->setChecked(true);
  layout->addStretch(1);
}

void PluginHubPage::applyFilters() {
  if (!m_storeScroll) return;
  const QString query = m_search ? m_search->text().trimmed() : QString();
  const QString platform =
      m_platformFilter ? m_platformFilter->currentData().toString() : QString();
  QWidget* previous = m_storeScroll->takeWidget();
  if (previous) previous->deleteLater();
  m_storeGrid = new QWidget(m_storeScroll);
  m_storeGrid->setObjectName(QStringLiteral("pluginStoreGrid"));
  m_storeGrid->setAutoFillBackground(false);
  m_storeGrid->setStyleSheet(QStringLiteral("QWidget#pluginStoreGrid { background: transparent; }"));
  QList<PluginStoreEntry> matches;
  for (const PluginStoreEntry& entry : m_catalog) {
    if (!m_category.isEmpty() && entry.category != m_category) continue;
    if (!platform.isEmpty() &&
        !entry.platforms.contains(platform, Qt::CaseInsensitive))
      continue;
    const QString haystack =
        QStringList{entry.name, entry.description, entry.category, entry.publisher,
                    entry.platforms.join(QLatin1Char(' ')),
                    entry.routes.join(QLatin1Char(' '))}
            .join(QLatin1Char(' '));
    if (!query.isEmpty() &&
        !haystack.contains(query, Qt::CaseInsensitive))
      continue;
    matches.append(entry);
  }
  if (matches.isEmpty()) {
    auto* emptyLayout = new QVBoxLayout(m_storeGrid);
    emptyLayout->addStretch(1);
    auto* card = new QFrame(m_storeGrid);
    card->setObjectName(QStringLiteral("pluginEmptyCard"));
    card->setMinimumSize(420, 124);
    card->setMaximumWidth(520);
    auto* cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(28, 24, 28, 24);
    auto* title = new QLabel(text("No plugins match your filters."), card);
    title->setObjectName(QStringLiteral("pluginEmptyTitle"));
    title->setAlignment(Qt::AlignCenter);
    title->setWordWrap(true);
    cardLayout->addWidget(title);
    emptyLayout->addWidget(card, 0, Qt::AlignHCenter);
    emptyLayout->addStretch(2);
  } else {
    auto* flow = new FlowLayout(m_storeGrid, 0, 12, 12);
    for (const PluginStoreEntry& entry : matches)
      flow->addWidget(makePluginCard(entry));
  }
  m_storeScroll->setWidget(m_storeGrid);
}

QWidget* PluginHubPage::makePluginCard(const PluginStoreEntry& entry) {
  const bool installed = m_installedIds.contains(entry.id);
  auto* card = new QFrame;
  card->setObjectName(QStringLiteral("pluginCard"));
  card->setProperty("pluginId", entry.id);
  card->setProperty("installed", installed);
  card->setFixedWidth(300);
  card->setMinimumHeight(330);
  auto* layout = new QVBoxLayout(card);
  layout->setContentsMargins(15, 14, 15, 14);
  layout->setSpacing(7);

  auto* titleRow = new QHBoxLayout;
  auto* name = new QLabel(entry.name, card);
  name->setObjectName(QStringLiteral("pluginCardName"));
  name->setWordWrap(true);
  name->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
  auto* version = makePill(QStringLiteral("versionBadge"),
                           QStringLiteral("v") + entry.version, card);
  titleRow->addWidget(name, 1, Qt::AlignTop);
  titleRow->addWidget(version, 0, Qt::AlignTop);
  layout->addLayout(titleRow);

  auto* publisherRow = new QHBoxLayout;
  publisherRow->setSpacing(6);
  auto* publisher = new QLabel(
      entry.publisher.isEmpty() ? QStringLiteral("Unknown") : entry.publisher,
      card);
  publisher->setObjectName(QStringLiteral("pluginCardPublisher"));
  publisherRow->addWidget(publisher);
  if (entry.publisherVerified) {
    auto* verified = makePill(QStringLiteral("verifiedBadge"),
                              QStringLiteral("✓ ") + text("Verified"), card);
    publisherRow->addWidget(verified);
  }
  publisherRow->addStretch(1);
  layout->addLayout(publisherRow);

  auto* metaRow = new QHBoxLayout;
  metaRow->setSpacing(6);
  if (!entry.category.isEmpty())
    metaRow->addWidget(makePill(QStringLiteral("categoryChip"),
                                entry.category, card));
  if (installed)
    metaRow->addWidget(makePill(QStringLiteral("installedBadge"),
                                text("Installed"), card));
  metaRow->addStretch(1);
  layout->addLayout(metaRow);

  auto* routeHost = new QWidget(card);
  routeHost->setObjectName(QStringLiteral("pluginRouteHost"));
  auto* routeFlow = new FlowLayout(routeHost, 0, 5, 5);
  const int routeCount = qMin(3, entry.routes.size());
  for (int i = 0; i < routeCount; ++i)
    routeFlow->addWidget(makePill(QStringLiteral("pluginRoutePill"),
                                  entry.routes.at(i), routeHost));
  if (entry.routes.size() > routeCount)
    routeFlow->addWidget(makePill(QStringLiteral("pluginRoutePill"),
        QStringLiteral("+%1").arg(entry.routes.size() - routeCount), routeHost));
  layout->addWidget(routeHost);

  auto* description = new QLabel(entry.description, card);
  description->setObjectName(QStringLiteral("pluginCardDescription"));
  description->setWordWrap(true);
  description->setMinimumHeight(44);
  description->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
  description->setAlignment(Qt::AlignTop | Qt::AlignLeft);
  layout->addWidget(description);

  auto* downloads = new QLabel(
      QStringLiteral("↓ %1 %2")
          .arg(QLocale().toString(entry.downloads), text("Downloads")),
      card);
  downloads->setObjectName(QStringLiteral("pluginCardDownloads"));
  layout->addWidget(downloads);
  layout->addStretch(1);

  auto* actions = new QHBoxLayout;
  actions->setSpacing(8);
  auto* details = new QPushButton(text("Details"), card);
  details->setObjectName(QStringLiteral("pluginDetailsButton"));
  details->setProperty("role", "ghost");
  details->setCursor(Qt::PointingHandCursor);
  auto* install = new QPushButton(card);
  install->setObjectName(QStringLiteral("pluginInstallButton"));
  install->setProperty("role", "primary");
  install->setMinimumHeight(34);
  install->setCursor(Qt::PointingHandCursor);
  if (installed) {
    install->setText(text("Run"));
    connect(install, &QPushButton::clicked, this,
            [this, id = entry.id] { selectInstalledPlugin(id); });
  } else if (entry.installable) {
    install->setText(text("Install"));
    connect(install, &QPushButton::clicked, this,
            [this, entry] { beginDownload(entry); });
  } else {
    install->setText(text("Unavailable"));
    install->setEnabled(false);
  }
  connect(details, &QPushButton::clicked, this,
          [this, entry] { showPluginDetails(entry); });
  actions->addWidget(details);
  actions->addWidget(install, 1);
  layout->addLayout(actions);
  return card;
}

void PluginHubPage::showPluginDetails(const PluginStoreEntry& entry) {
  QString markdown = QStringLiteral("# %1\n\n").arg(entry.name);
  markdown += QStringLiteral("- **%1:** %2\n").arg(text("Version"), entry.version);
  markdown += QStringLiteral("- **%1:** %2\n").arg(text("Publisher"),
      entry.publisher.isEmpty() ? QStringLiteral("Unknown") : entry.publisher);
  if (!entry.category.isEmpty())
    markdown += QStringLiteral("- **%1:** %2\n").arg(text("Category"),
                                                    entry.category);
  if (!entry.platforms.isEmpty())
    markdown += QStringLiteral("- **%1:** %2\n")
                    .arg(QStringLiteral("Platforms"),
                         entry.platforms.join(QStringLiteral(", ")));
  if (!entry.routes.isEmpty())
    markdown += QStringLiteral("- **%1:** %2\n")
                    .arg(QStringLiteral("Routes"),
                         entry.routes.join(QStringLiteral(", ")));
  markdown += QStringLiteral("\n**SHA-256**\n\n```\n%1\n```\n\n---\n\n")
                  .arg(entry.sha256);
  markdown += entry.readme.isEmpty() ? entry.description : entry.readme;

  QDialog dialog(this);
  dialog.setObjectName(QStringLiteral("pluginDetailsDialog"));
  dialog.setWindowTitle(entry.name + QStringLiteral(" — ") + text("Details"));
  dialog.resize(780, 640);
  auto* layout = new QVBoxLayout(&dialog);
  auto* browser = new QTextBrowser(&dialog);
  browser->setObjectName(QStringLiteral("pluginReadmeView"));
  browser->setOpenExternalLinks(true);
  browser->setMarkdown(markdown);
  layout->addWidget(browser, 1);
  auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, &dialog);
  auto* storeButton =
      buttons->addButton(text("Open Web Store"), QDialogButtonBox::ActionRole);
  connect(storeButton, &QPushButton::clicked, &dialog, [] {
    QDesktopServices::openUrl(QUrl(QStringLiteral("https://store.openrom.dpdns.org")));
  });
  connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
  layout->addWidget(buttons);
  dialog.exec();
}

void PluginHubPage::selectInstalledPlugin(const QString& pluginId) {
  auto* tabs = findChild<QTabWidget*>(QStringLiteral("pluginHubTabs"));
  if (tabs) tabs->setCurrentIndex(1);
  for (int i = 0; i < m_installedList->count(); ++i) {
    if (m_installedList->item(i)->data(Qt::UserRole).toString() == pluginId) {
      m_installedList->setCurrentRow(i);
      return;
    }
  }
}

void PluginHubPage::installById(const QString& pluginId) {
  if (m_catalog.isEmpty()) {
    m_pendingPluginId = pluginId;
    fetchCatalog();
    return;
  }
  const auto it = std::find_if(m_catalog.cbegin(), m_catalog.cend(),
      [&pluginId](const PluginStoreEntry& entry) { return entry.id == pluginId; });
  if (it == m_catalog.cend()) {
    m_status->setText(QStringLiteral("Plugin %1 is not present in the loaded catalog.").arg(pluginId));
    return;
  }
  if (!it->installable) {
    m_status->setText(QStringLiteral("Plugin %1 has no verified downloadable package.")
                          .arg(pluginId));
    return;
  }
  beginDownload(*it);
}

void PluginHubPage::beginDownload(const PluginStoreEntry& entry) {
  if (m_downloadReply || (m_coreThread && m_coreThread->isRunning())) return;
  if (!entry.installable) {
    m_status->setText(QStringLiteral("Plugin %1 has no verified downloadable package.")
                          .arg(entry.id));
    return;
  }
  QMessageBox warning(this);
  warning.setWindowTitle(QStringLiteral("Install plugin"));
  warning.setText(QStringLiteral(
      "Install “%1” from %2? The archive will be SHA-256 verified before installation.")
                      .arg(entry.name, entry.publisher));
  QPushButton* install =
      warning.addButton(QStringLiteral("Install"), QMessageBox::AcceptRole);
  warning.addButton(QMessageBox::Cancel);
  warning.exec();
  if (warning.clickedButton() != install) return;
  m_pendingEntry = entry;
  m_downloadBytes = 0;
  delete m_downloadHash;
  m_downloadHash = new QCryptographicHash(QCryptographicHash::Sha256);
  delete m_downloadFile;
  m_downloadFile = new QTemporaryFile(QDir::tempPath() +
                                      QStringLiteral("/openrom-plugin-XXXXXX.orplug"),
                                      this);
  m_downloadFile->setAutoRemove(true);
  if (!m_downloadFile->open()) {
    m_status->setText(QStringLiteral("Could not create temporary plugin archive."));
    return;
  }
  auto request = QNetworkRequest(QUrl(entry.downloadUrl));
  request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                       QNetworkRequest::NoLessSafeRedirectPolicy);
  m_downloadReply = m_network->get(request);
  QTimer::singleShot(60000, m_downloadReply, [reply = m_downloadReply] {
    if (reply->isRunning()) reply->abort();
  });
  connect(m_downloadReply, &QNetworkReply::readyRead, this, [this] {
    if (!m_downloadReply || !m_downloadFile || !m_downloadHash) return;
    const QByteArray block = m_downloadReply->readAll();
    m_downloadBytes += block.size();
    if (m_downloadBytes > m_maxDownloadBytes ||
        m_downloadFile->write(block) != block.size()) {
      m_downloadReply->abort();
      m_status->setText(QStringLiteral("Plugin download exceeded the size limit or could not be saved."));
      return;
    }
    m_downloadHash->addData(block);
  });
  connect(m_downloadReply, &QNetworkReply::finished,
          this, &PluginHubPage::finishDownload);
  m_status->setText(QStringLiteral("Downloading %1…").arg(entry.name));
}

void PluginHubPage::finishDownload() {
  QNetworkReply* reply = m_downloadReply;
  m_downloadReply = nullptr;
  const QString networkError = reply->errorString();
  const bool networkOk = reply->error() == QNetworkReply::NoError;
  const QByteArray finalBlock = reply->isOpen() ? reply->readAll() : QByteArray();
  reply->deleteLater();
  if (!finalBlock.isEmpty() && m_downloadFile && m_downloadHash) {
    m_downloadBytes += finalBlock.size();
    if (m_downloadBytes <= m_maxDownloadBytes &&
        m_downloadFile->write(finalBlock) == finalBlock.size())
      m_downloadHash->addData(finalBlock);
  }
  if (!networkOk || !m_downloadFile || m_downloadBytes <= 0 ||
      m_downloadBytes > m_maxDownloadBytes) {
    m_status->setText(QStringLiteral("Plugin download failed: %1").arg(networkError));
    return;
  }
  m_downloadFile->flush();
  const QString actualHash = QString::fromLatin1(m_downloadHash->result().toHex());
  if (actualHash.compare(m_pendingEntry.sha256, Qt::CaseInsensitive) != 0) {
    m_status->setText(QStringLiteral("Plugin SHA-256 verification failed; nothing was installed."));
    m_downloadFile->close();
    return;
  }
  const QString archivePath = m_downloadFile->fileName();
  const QString directory = m_pluginsDirectory;
  const PluginStoreEntry entry = m_pendingEntry;
  const QString core = QStringLiteral(OPENROM_CORE_VERSION);
  m_downloadFile->close();
  runCoreJsonTask([archivePath, directory, entry, core] {
    return openrom_plugin_install_json(archivePath.toUtf8().constData(),
        directory.toUtf8().constData(), entry.sha256.toUtf8().constData(),
        entry.id.toUtf8().constData(), entry.version.toUtf8().constData(),
        core.toUtf8().constData());
  }, [this, entry](const QString& result) {
    const QJsonObject object = parseCoreObject(result);
    if (!object.value(QStringLiteral("success")).toBool()) {
      m_status->setText(object.value(QStringLiteral("error")).toString(
          QStringLiteral("Core rejected the plugin archive.")));
      return;
    }
    m_status->setText(QStringLiteral("Installed %1.").arg(entry.name));
    refreshInstalledList(entry.id);
    emit pluginInstalled(entry.id);
  });
}

void PluginHubPage::runCoreJsonTask(
    std::function<char*()> task,
    std::function<void(const QString&)> completion) {
  if (m_coreThread && m_coreThread->isRunning()) {
    m_status->setText(QStringLiteral("Another plugin operation is still running."));
    return;
  }
  auto* thread = new QThread(this);
  auto* worker = new CoreJsonWorker;
  const auto result = std::make_shared<QString>();
  worker->task = std::move(task);
  worker->moveToThread(thread);
  connect(thread, &QThread::started, worker, &CoreJsonWorker::run);
  connect(worker, &CoreJsonWorker::finished, this,
          [result](const QString& value) { *result = value; },
          Qt::DirectConnection);
  connect(worker, &CoreJsonWorker::finished, thread, &QThread::quit);
  connect(thread, &QThread::finished, worker, &QObject::deleteLater);
  connect(thread, &QThread::finished, this,
          [this, thread, result, completion = std::move(completion)] {
    if (m_coreThread == thread) m_coreThread = nullptr;
    thread->deleteLater();
    completion(*result);
  });
  m_coreThread = thread;
  thread->start();
}

void PluginHubPage::refreshInstalled() {
  refreshInstalledList();
}

void PluginHubPage::refreshInstalledList(const QString& selectedId) {
  const QString directory = m_pluginsDirectory;
  const QString core = QStringLiteral(OPENROM_CORE_VERSION);
  runCoreJsonTask([directory, core] {
    return openrom_plugin_list_json(directory.toUtf8().constData(),
                                     core.toUtf8().constData());
  }, [this, selectedId](const QString& result) {
    const QJsonObject object = parseCoreObject(result);
    m_installedList->clear();
    m_installedIds.clear();
    const QJsonArray plugins = object.value(QStringLiteral("plugins")).toArray();
    for (const QJsonValue& pluginValue : plugins) {
      const QJsonObject plugin = pluginValue.toObject();
      const QString id = plugin.value(QStringLiteral("id")).toString();
      m_installedIds.insert(id);
      const QString name = plugin.value(QStringLiteral("name")).toString(id);
      const QString version = plugin.value(QStringLiteral("version")).toString();
      auto* item = new QListWidgetItem(QStringLiteral("%1  (%2)").arg(name, version),
                                       m_installedList);
      item->setData(Qt::UserRole, id);
    }
    if (!selectedId.isEmpty()) {
      for (int i = 0; i < m_installedList->count(); ++i) {
        if (m_installedList->item(i)->data(Qt::UserRole).toString() == selectedId) {
          m_installedList->setCurrentRow(i);
          break;
        }
      }
    }
    applyFilters();
    if (!object.value(QStringLiteral("success")).toBool() &&
        !object.value(QStringLiteral("error")).toString().isEmpty())
      m_status->setText(object.value(QStringLiteral("error")).toString());
  });
}

#include "plugin_hub_page.moc"
