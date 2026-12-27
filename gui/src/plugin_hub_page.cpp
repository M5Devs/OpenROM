#include "plugin_hub_page.h"

#include "plugin_action_panel.h"
#include "openrom.h"

#include <QComboBox>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSaveFile>
#include <QStandardPaths>
#include <QTabWidget>
#include <QTemporaryFile>
#include <QThread>
#include <QTimer>
#include <QUrl>
#include <QVBoxLayout>

#include <algorithm>
#include <memory>

namespace {
QString text(const char* source) {
  return QCoreApplication::translate("OpenROM", source);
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
  auto* filterRow = new QHBoxLayout;
  m_categoryFilter = new QComboBox(store);
  m_categoryFilter->setObjectName(QStringLiteral("pluginCategoryFilter"));
  m_categoryFilter->addItem(text("All"));
  m_platformFilter = new QComboBox(store);
  m_platformFilter->setObjectName(QStringLiteral("pluginPlatformFilter"));
  m_platformFilter->addItem(text("All"));
  auto* refresh = new QPushButton(text("Refresh catalogue"), store);
  refresh->setObjectName(QStringLiteral("pluginCatalogRefresh"));
  filterRow->addWidget(m_categoryFilter);
  filterRow->addWidget(m_platformFilter);
  filterRow->addStretch(1);
  filterRow->addWidget(refresh);
  storeLayout->addLayout(filterRow);
  auto* storeBody = new QHBoxLayout;
  m_storeList = new QListWidget(store);
  m_storeList->setObjectName(QStringLiteral("pluginStoreList"));
  m_storeDetails = new QLabel(store);
  m_storeDetails->setObjectName(QStringLiteral("pluginStoreDetails"));
  m_storeDetails->setWordWrap(true);
  m_storeDetails->setAlignment(Qt::AlignTop | Qt::AlignLeft);
  auto* detailPane = new QWidget(store);
  auto* detailLayout = new QVBoxLayout(detailPane);
  detailLayout->addWidget(m_storeDetails, 1);
  m_installButton = new QPushButton(text("Install"), detailPane);
  m_installButton->setObjectName(QStringLiteral("pluginInstallButton"));
  detailLayout->addWidget(m_installButton);
  storeBody->addWidget(m_storeList, 1);
  storeBody->addWidget(detailPane, 2);
  storeLayout->addLayout(storeBody, 1);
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
  actionLayout->addWidget(new QLabel(QStringLiteral("Select an installed plugin."), m_actionHost));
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
  connect(m_categoryFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
          this, &PluginHubPage::applyFilters);
  connect(m_platformFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
          this, &PluginHubPage::applyFilters);
  connect(m_storeList, &QListWidget::currentRowChanged, this,
          &PluginHubPage::showSelectedPlugin);
  connect(m_installButton, &QPushButton::clicked, this, [this] {
    const int row = m_storeList->currentRow();
    if (row >= 0 && row < m_storeList->count()) {
      const QString id = m_storeList->item(row)->data(Qt::UserRole).toString();
      const auto entry = std::find_if(m_catalog.cbegin(), m_catalog.cend(),
          [&id](const PluginStoreEntry& candidate) { return candidate.id == id; });
      if (entry != m_catalog.cend()) beginDownload(*entry);
    }
  });
  connect(refreshInstalledButton, &QPushButton::clicked,
          this, [this] { refreshInstalledList(); });
  connect(m_installedList, &QListWidget::currentRowChanged, this, [this](int row) {
    while (QLayoutItem* item = m_actionHost->layout()->takeAt(0)) {
      if (QWidget* widget = item->widget()) widget->deleteLater();
      delete item;
    }
    if (row < 0 || row >= m_installedList->count()) return;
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
  m_categoryFilter->setItemText(0, text("All"));
  m_platformFilter->setItemText(0, text("All"));
  findChild<QPushButton*>(QStringLiteral("pluginCatalogRefresh"))
      ->setText(text("Refresh catalogue"));
  findChild<QPushButton*>(QStringLiteral("installedPluginRefresh"))
      ->setText(text("Refresh catalogue"));
  findChild<QPushButton*>(QStringLiteral("pluginBuilderInit"))->setText(text("New"));
  findChild<QPushButton*>(QStringLiteral("pluginBuilderValidate"))->setText(text("Validate"));
  findChild<QPushButton*>(QStringLiteral("pluginBuilderPack"))
      ->setText(text("Build .orplug"));
  showSelectedPlugin();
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
  QStringList categories;
  QStringList platforms;
  for (const PluginStoreEntry& entry : m_catalog) {
    if (!entry.category.isEmpty()) categories.append(entry.category);
    platforms.append(entry.platforms);
  }
  categories.removeDuplicates();
  platforms.removeDuplicates();
  const QString category = m_categoryFilter->currentData().toString();
  const QString platform = m_platformFilter->currentData().toString();
  m_categoryFilter->clear();
  m_categoryFilter->addItem(text("All"), QString());
  for (const QString& value : categories) m_categoryFilter->addItem(value, value);
  m_platformFilter->clear();
  m_platformFilter->addItem(text("All"), QString());
  for (const QString& value : platforms) m_platformFilter->addItem(value, value);
  m_categoryFilter->setCurrentIndex(qMax(0, m_categoryFilter->findData(category)));
  m_platformFilter->setCurrentIndex(qMax(0, m_platformFilter->findData(platform)));
  applyFilters();
  m_status->setText(QStringLiteral("Loaded %1 marketplace plugins.").arg(m_catalog.size()));
  if (!m_pendingPluginId.isEmpty()) {
    const QString pending = m_pendingPluginId;
    m_pendingPluginId.clear();
    installById(pending);
  }
}

void PluginHubPage::applyFilters() {
  const QString category = m_categoryFilter->currentData().toString();
  const QString platform = m_platformFilter->currentData().toString();
  const int previous = m_storeList->currentRow();
  m_storeList->clear();
  for (const PluginStoreEntry& entry : m_catalog) {
    if (!category.isEmpty() && entry.category != category) continue;
    if (!platform.isEmpty() && !entry.platforms.contains(platform)) continue;
    auto* item = new QListWidgetItem(
        QStringLiteral("%1  (%2)%3").arg(entry.name, entry.version,
            m_installedIds.contains(entry.id)
                ? QStringLiteral("  — Installed") : QString()), m_storeList);
    item->setData(Qt::UserRole, entry.id);
  }
  if (m_storeList->count())
    m_storeList->setCurrentRow(qBound(0, previous, m_storeList->count() - 1));
  else
    showSelectedPlugin();
}

void PluginHubPage::showSelectedPlugin() {
  const int row = m_storeList->currentRow();
  if (row < 0 || row >= m_storeList->count()) {
    m_storeDetails->clear();
    m_installButton->setEnabled(false);
    return;
  }
  const QString id = m_storeList->item(row)->data(Qt::UserRole).toString();
  const auto found = std::find_if(m_catalog.cbegin(), m_catalog.cend(),
      [&id](const PluginStoreEntry& candidate) { return candidate.id == id; });
  if (found == m_catalog.cend()) return;
  const PluginStoreEntry& entry = *found;
  const QString verified = entry.publisherVerified
      ? text("Verified publisher") : QStringLiteral("Publisher not verified");
  m_storeDetails->setText(
      QStringLiteral("<b>%1</b><br>Version %2<br>%3<br><br>%4<br><br>"
                     "Publisher: %5 (%6)<br>Platforms: %7<br>SHA-256: %8<br>%9")
          .arg(entry.name.toHtmlEscaped(), entry.version.toHtmlEscaped(),
               entry.category.toHtmlEscaped(), entry.description.toHtmlEscaped(),
               entry.publisher.toHtmlEscaped(), verified,
               entry.platforms.join(QStringLiteral(", ")).toHtmlEscaped(),
               entry.sha256.toHtmlEscaped(),
               m_installedIds.contains(entry.id) ? text("Installed")
                                                  : QStringLiteral("Available")));
  m_installButton->setText(m_installedIds.contains(entry.id)
                               ? text("Installed")
                               : text("Install"));
  m_installButton->setEnabled(entry.installable &&
                              !m_installedIds.contains(entry.id));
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
      applyFilters();
    }
    if (!object.value(QStringLiteral("success")).toBool() &&
        !object.value(QStringLiteral("error")).toString().isEmpty())
      m_status->setText(object.value(QStringLiteral("error")).toString());
  });
}

#include "plugin_hub_page.moc"
