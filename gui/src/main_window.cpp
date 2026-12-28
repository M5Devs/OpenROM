#include "main_window.h"

#include "conversion_worker.h"
#include "operation_worker.h"
#include "plugin_hub_page.h"
#include "settings_page.h"
#include "theme_engine.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QCoreApplication>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QMimeData>
#include <QPlainTextEdit>
#include <QSettings>
#include <QStandardPaths>
#include <QProgressBar>
#include <QPushButton>
#include <QLineEdit>
#include <QStackedWidget>
#include <QSignalBlocker>
#include <QStatusBar>
#include <QThread>
#include <QTimer>
#include <QTextEdit>
#include <QListWidgetItem>
#include <QUrl>
#include <QVBoxLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QPointer>
#include <QMetaObject>

#include <stdexcept>
#include <vector>

namespace {
QString text(const char* source) {
  return QCoreApplication::translate("OpenROM", source);
}
}

MainWindow::MainWindow(QString initialLocale, QWidget* parent)
    : QMainWindow(parent), m_themeEngine(new ThemeEngine) {
  QSettings settings;
  m_pluginsDirectory =
#ifdef _WIN32
      QDir(qEnvironmentVariable("APPDATA", QDir::homePath()))
          .absoluteFilePath(QStringLiteral("OpenROM/plugins"));
#else
      (QFileInfo(QDir(QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation))
                     .filePath(QStringLiteral("openrom"))).isDir()
           ? QDir(QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation))
                 .absoluteFilePath(QStringLiteral("openrom/plugins"))
           : QDir::home().absoluteFilePath(QStringLiteral(".openrom/plugins")));
#endif
  m_raEnabled = settings.value(QStringLiteral("online/retroAchievementsEnabled"), false).toBool();
  m_raUsername = settings.value(QStringLiteral("online/retroAchievementsUsername")).toString();
  m_hasheousEnabled = settings.value(QStringLiteral("online/hasheousEnabled"), false).toBool();
  m_currentSkinPath = settings.value(QStringLiteral("ui/skinPath")).toString();
  setWindowTitle(QStringLiteral("OpenROM"));
  setWindowIcon(QIcon(QStringLiteral(":/openrom.png")));
  resize(1120, 740);
  setAcceptDrops(true);
  setLocale(initialLocale);
  buildUi();
  applyTheme(m_themeSelector->currentText());
}

MainWindow::~MainWindow() {
  if (m_operationThread) {
    m_operationThread->quit();
    m_operationThread->wait();
  }
  if (m_thread) {
    m_thread->quit();
    m_thread->wait();
  }
  const OpenRomWatchHandle watchHandle = m_watchHandle.load();
  if (watchHandle) {
    openrom_watch_folder_stop(watchHandle);
    while (openrom_watch_folder_is_running(watchHandle))
      QThread::msleep(10);
    openrom_watch_folder_stop(watchHandle);
    m_watchHandle.store(0);
  }
  delete m_themeEngine;
}

void MainWindow::buildUi() {
  auto* root = new QWidget(this);
  auto* shell = new QHBoxLayout(root);
  shell->setContentsMargins(0, 0, 0, 0);
  shell->setSpacing(0);

  auto* sidebar = new QFrame(root);
  sidebar->setObjectName(QStringLiteral("sidebar"));
  sidebar->setFixedWidth(220);
  auto* side = new QVBoxLayout(sidebar);
  side->setContentsMargins(18, 24, 18, 18);
  auto* brand = new QLabel(QStringLiteral("OPENROM"), sidebar);
  QFont brandFont = brand->font();
  brandFont.setBold(true);
  brandFont.setPointSize(16);
  brand->setFont(brandFont);
  side->addWidget(brand);
  m_converterNav = new QPushButton(sidebar);
  m_converterNav->setMinimumHeight(42);
  side->addWidget(m_converterNav);
  m_toolsNav = new QPushButton(sidebar);
  m_syncNav = new QPushButton(sidebar);
  m_patcherNav = new QPushButton(sidebar);
  m_pluginsNav = new QPushButton(sidebar);
  m_settingsNav = new QPushButton(sidebar);
  side->addWidget(m_toolsNav);
  side->addWidget(m_syncNav);
  side->addWidget(m_patcherNav);
  side->addWidget(m_pluginsNav);
  side->addWidget(m_settingsNav);
  side->addStretch(1);
  m_languageLabel = new QLabel(sidebar);
  side->addWidget(m_languageLabel);
  m_localeSelector = new QComboBox(sidebar);
  m_localeSelector->setObjectName(QStringLiteral("mainLocaleSelector"));
  const QList<QPair<QString, QString>> locales = {
      {"English", "en"}, {"العربية", "ar"}, {"Deutsch", "de"},
      {"Español", "es"}, {"Français", "fr"}, {"Italiano", "it"},
      {"日本語", "ja"}, {"Português", "pt"}, {"Русский", "ru"},
      {"Türkçe", "tr"}, {"简体中文", "zh"}, {"繁體中文", "zh_TW"}};
  for (const auto& locale : locales)
    m_localeSelector->addItem(locale.first, locale.second);
  side->addWidget(m_localeSelector);
  m_themeLabel = new QLabel(sidebar);
  side->addWidget(m_themeLabel);
  m_themeSelector = new QComboBox(sidebar);
  m_themeSelector->addItems({"Gaming", "Cyberpunk", "Terminal", "Minimal"});
  const QSettings settings;
  m_themeSelector->setCurrentText(settings.value(QStringLiteral("ui/theme"),
                                                  QStringLiteral("Gaming")).toString());
  side->addWidget(m_themeSelector);
  m_importThemeButton = new QPushButton(sidebar);
  side->addWidget(m_importThemeButton);
  m_wallpaperToggle = new QCheckBox(text("Enable wallpaper"), sidebar);
  m_wallpaperToggle->setToolTip(text("Disabled by default for low-end PCs."));
  m_wallpaperToggle->setChecked(settings.value(QStringLiteral("ui/wallpaperEnabled"), false).toBool());
  side->addWidget(m_wallpaperToggle);
  shell->addWidget(sidebar);

  auto* content = new QFrame(root);
  content->setObjectName(QStringLiteral("content"));
  auto* contentLayout = new QVBoxLayout(content);
  contentLayout->setContentsMargins(0, 0, 0, 0);
  m_pages = new QStackedWidget(content);
  m_pages->setObjectName(QStringLiteral("mainPages"));
  contentLayout->addWidget(m_pages);
  auto* converterPage = new QWidget(m_pages);
  auto* layout = new QVBoxLayout(converterPage);
  layout->setContentsMargins(34, 28, 34, 26);
  layout->setSpacing(14);
  m_title = new QLabel(converterPage);
  QFont titleFont = m_title->font();
  titleFont.setBold(true);
  titleFont.setPointSize(22);
  m_title->setFont(titleFont);
  layout->addWidget(m_title);
  m_dropHint = new QLabel(converterPage);
  m_dropHint->setMinimumHeight(68);
  m_dropHint->setAlignment(Qt::AlignCenter);
  m_dropHint->setStyleSheet(QStringLiteral("border: 1px dashed #555d70;"));
  layout->addWidget(m_dropHint);

  auto* browseRow = new QHBoxLayout;
  m_browseButton = new QPushButton(converterPage);
  m_folderButton = new QPushButton(converterPage);
  m_clearButton = new QPushButton(converterPage);
  browseRow->addWidget(m_browseButton);
  browseRow->addWidget(m_folderButton);
  browseRow->addStretch(1);
  browseRow->addWidget(m_clearButton);
  layout->addLayout(browseRow);
  m_fileList = new QListWidget(converterPage);
  m_fileList->setMinimumHeight(110);
  layout->addWidget(m_fileList, 1);

  auto* options = new QHBoxLayout;
  m_presetSelector = new QComboBox(converterPage);
  m_presetSelector->addItem(text("Manual"), "manual");
  m_presetSelector->addItem("PCSX2", "pcsx2");
  m_presetSelector->addItem("DuckStation", "duckstation");
  m_presetSelector->addItem("PPSSPP", "ppsspp");
  m_presetSelector->addItem("Dolphin", "dolphin");
  m_presetSelector->addItem("EmuDeck", "emudeck");
  m_presetSelector->addItem("RetroDECK", "retrodeck");
  m_presetSelector->addItem("Batocera", "batocera");
  m_formatSelector = new QComboBox(converterPage);
  m_formatSelector->addItems({"CHD", "CSO", "ZSO", "RVZ", "ISO", "CISO",
                              "WBFS", "GCZ", "NKit.ISO"});
  m_presetLabel = new QLabel(converterPage);
  options->addWidget(m_presetLabel);
  options->addWidget(m_presetSelector, 1);
  m_formatLabel = new QLabel(converterPage);
  options->addWidget(m_formatLabel);
  options->addWidget(m_formatSelector, 1);
  layout->addLayout(options);

  auto* toggles = new QHBoxLayout;
  m_simdToggle = new QCheckBox(text("SIMD mode"), converterPage);
  m_verifyToggle = new QCheckBox(text("--verify-after"), converterPage);
  m_deleteToggle = new QCheckBox(text("--delete-source"), converterPage);
  m_simdToggle->setChecked(settings.value(QStringLiteral("conversion/simd"), false).toBool());
  m_verifyToggle->setChecked(settings.value(QStringLiteral("conversion/verifyAfter"), false).toBool());
  m_deleteToggle->setChecked(settings.value(QStringLiteral("conversion/deleteSource"), false).toBool());
  toggles->addWidget(m_simdToggle);
  toggles->addWidget(m_verifyToggle);
  toggles->addWidget(m_deleteToggle);
  toggles->addStretch(1);
  layout->addLayout(toggles);

  auto* outputRow = new QHBoxLayout;
  m_outputLabel = new QLabel(QDir::homePath() + QStringLiteral("/OpenROM"), converterPage);
  m_outputBrowseButton = new QPushButton(converterPage);
  m_outputTitle = new QLabel(converterPage);
  outputRow->addWidget(m_outputTitle);
  outputRow->addWidget(m_outputLabel, 1);
  outputRow->addWidget(m_outputBrowseButton);
  layout->addLayout(outputRow);
  m_progress = new QProgressBar(converterPage);
  m_progress->setRange(0, 100);
  m_progress->setValue(0);
  layout->addWidget(m_progress);
  auto* bottom = new QHBoxLayout;
  m_logToggle = new QCheckBox(text("Show terminal log"), converterPage);
  m_convertButton = new QPushButton(converterPage);
  m_convertButton->setMinimumHeight(42);
  bottom->addWidget(m_logToggle);
  bottom->addStretch(1);
  bottom->addWidget(m_convertButton);
  layout->addLayout(bottom);
  m_log = new QPlainTextEdit(converterPage);
  m_log->setReadOnly(true);
  m_log->setMaximumBlockCount(1000);
  m_log->setVisible(false);
  m_log->setMinimumHeight(120);
  layout->addWidget(m_log);
  m_pages->addWidget(converterPage);
  m_pages->addWidget(createToolsPage());
  m_pages->addWidget(createSyncPage());
  m_pages->addWidget(createPatcherPage());
  m_pluginHub = new PluginHubPage(m_pluginsDirectory, m_pages);
  m_pages->addWidget(m_pluginHub);
  m_settingsPage = static_cast<SettingsPage*>(createSettingsPage());
  m_pages->addWidget(m_settingsPage);
  shell->addWidget(content, 1);
  setCentralWidget(root);

  connect(m_browseButton, &QPushButton::clicked, this, &MainWindow::browseFiles);
  connect(m_folderButton, &QPushButton::clicked, this, &MainWindow::browseFolder);
  connect(m_clearButton, &QPushButton::clicked, this, [this] {
    m_paths.clear();
    m_fileList->clear();
  });
  connect(m_outputBrowseButton, &QPushButton::clicked, this, [this] {
    const QString dir = QFileDialog::getExistingDirectory(this, text("Output folder"),
                                                           m_outputLabel->text());
    if (!dir.isEmpty()) m_outputLabel->setText(dir);
  });
  connect(m_convertButton, &QPushButton::clicked, this, &MainWindow::startConversion);
  connect(m_converterNav, &QPushButton::clicked, this, [this] { m_pages->setCurrentIndex(0); });
  connect(m_toolsNav, &QPushButton::clicked, this, [this] { m_pages->setCurrentIndex(1); });
  connect(m_syncNav, &QPushButton::clicked, this, [this] { m_pages->setCurrentIndex(2); });
  connect(m_patcherNav, &QPushButton::clicked, this, [this] { m_pages->setCurrentIndex(3); });
  connect(m_pluginsNav, &QPushButton::clicked, this, [this] { m_pages->setCurrentIndex(4); });
  connect(m_settingsNav, &QPushButton::clicked, this, [this] { m_pages->setCurrentIndex(5); });
  connect(m_logToggle, &QCheckBox::toggled, m_log, &QPlainTextEdit::setVisible);
  connect(m_themeSelector, &QComboBox::currentTextChanged,
          this, [this](const QString& preset) {
            m_currentSkinPath.clear();
            QSettings().setValue(QStringLiteral("ui/theme"), preset);
            QSettings().remove(QStringLiteral("ui/skinPath"));
            if (m_settingsPage) m_settingsPage->selectTheme(preset);
            applyTheme(preset);
          });
  connect(m_wallpaperToggle, &QCheckBox::toggled, this, [this](bool enabled) {
    QSettings().setValue(QStringLiteral("ui/wallpaperEnabled"), enabled);
    if (m_themeSelector->currentIndex() >= 0)
      applyTheme(m_themeSelector->currentText());
  });
  connect(m_importThemeButton, &QPushButton::clicked,
          this, &MainWindow::importSkin);
  connect(m_localeSelector, QOverload<int>::of(&QComboBox::currentIndexChanged),
          this, [this](int index) {
            if (index >= 0) setLocale(m_localeSelector->itemData(index).toString());
          });
  connect(m_deleteToggle, &QCheckBox::clicked, this, [this](bool checked) {
    if (checked && QMessageBox::warning(
            this, text("Delete source files?"),
            text("Original ROM files will be permanently deleted after a "
                 "successful conversion. Continue?"),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
      m_deleteToggle->setChecked(false);
  });
  const auto persistDefaults = [this] {
    QSettings settings;
    settings.setValue(QStringLiteral("conversion/simd"), m_simdToggle->isChecked());
    settings.setValue(QStringLiteral("conversion/verifyAfter"), m_verifyToggle->isChecked());
    settings.setValue(QStringLiteral("conversion/deleteSource"), m_deleteToggle->isChecked());
    if (m_settingsPage)
      m_settingsPage->setDefaultToggles(m_simdToggle->isChecked(),
          m_verifyToggle->isChecked(), m_deleteToggle->isChecked());
  };
  connect(m_simdToggle, &QCheckBox::toggled, this, [persistDefaults] { persistDefaults(); });
  connect(m_verifyToggle, &QCheckBox::toggled, this, [persistDefaults] { persistDefaults(); });
  connect(m_deleteToggle, &QCheckBox::toggled, this, [persistDefaults] { persistDefaults(); });
  retranslateUi();
}

void MainWindow::retranslateUi() {
  if (!m_converterNav) return;
  m_converterNav->setText(text("Converter"));
  m_toolsNav->setText(text("Tools"));
  m_syncNav->setText(text("Handheld Sync"));
  m_patcherNav->setText(text("Patcher"));
  m_pluginsNav->setText(text("Plugins"));
  m_settingsNav->setText(text("Settings"));
  m_languageLabel->setText(text("Language"));
  m_themeLabel->setText(text("Theme"));
  m_importThemeButton->setText(text("Import .orskin"));
  m_wallpaperToggle->setText(text("Enable wallpaper"));
  m_wallpaperToggle->setToolTip(text("Disabled by default for low-end PCs."));
  m_title->setText(text("Converter"));
  m_dropHint->setText(text("Drop ROM files or folders here"));
  m_browseButton->setText(text("Browse ROMs…"));
  m_folderButton->setText(text("Browse folder…"));
  m_clearButton->setText(text("Clear list"));
  m_presetLabel->setText(text("Preset"));
  m_presetSelector->setItemText(0, text("Manual"));
  m_formatLabel->setText(text("Target format"));
  m_simdToggle->setText(text("SIMD mode"));
  m_verifyToggle->setText(text("--verify-after"));
  m_deleteToggle->setText(text("--delete-source"));
  m_outputTitle->setText(text("Output"));
  m_outputBrowseButton->setText(text("Output folder…"));
  m_logToggle->setText(text("Show terminal log"));
  m_convertButton->setText(text("Convert"));
}

void MainWindow::runOperation(std::function<QString()> operation,
                              QPlainTextEdit* output,
                              std::function<void(bool, const QString&)> completion) {
  if (m_operationThread) return;
  m_operationThread = new QThread(this);
  auto* worker = new OperationWorker(std::move(operation));
  worker->moveToThread(m_operationThread);
  connect(m_operationThread, &QThread::started, worker, &OperationWorker::run);
  connect(worker, &OperationWorker::finished, this,
          [this, output, completion](bool success, const QString& message) {
            appendOperationResult(success, message);
            if (output) output->setPlainText(message);
            if (completion) completion(success, message);
          });
  connect(worker, &OperationWorker::finished, m_operationThread, &QThread::quit);
  connect(m_operationThread, &QThread::finished, worker, &QObject::deleteLater);
  connect(m_operationThread, &QThread::finished, m_operationThread, &QObject::deleteLater);
  connect(m_operationThread, &QThread::finished, this, [this] {
    m_operationThread = nullptr;
  });
  m_operationThread->start();
}

void MainWindow::appendOperationResult(bool success, const QString& message) {
  m_log->appendPlainText((success ? text("Completed: ") : text("Error: ")) + message);
  statusBar()->showMessage(message, success ? 10000 : 0);
  if (!success) QMessageBox::warning(this, text("OpenROM"), message);
  const QString prefix = QStringLiteral("WATCH_HANDLE:");
  if (success && message.startsWith(prefix)) {
    bool ok = false;
    const qulonglong handle = message.mid(prefix.size()).toULongLong(&ok);
    if (ok) m_watchHandle.store(static_cast<OpenRomWatchHandle>(handle));
  }
}

void MainWindow::watchLogCallback(const char* line, void* context) {
  auto* window = static_cast<MainWindow*>(context);
  if (!window || !line) return;
  const QString message = QString::fromUtf8(line);
  QMetaObject::invokeMethod(window, [window, message] {
    if (auto* log = window->findChild<QPlainTextEdit*>(QStringLiteral("watchLog")))
      log->appendPlainText(message);
  }, Qt::QueuedConnection);
}

void MainWindow::setLocale(const QString& locale) {
  if (m_translatorLoaded)
    qApp->removeTranslator(&m_translator);
  m_translatorLoaded = false;
  m_locale = locale;
  QSettings().setValue(QStringLiteral("ui/locale"), locale);
  const QString base = QStringLiteral("openrom_%1").arg(locale);
  const QStringList candidates = {
      QCoreApplication::applicationDirPath() + "/i18n/" + base + ".qm",
      QCoreApplication::applicationDirPath() + "/../Resources/i18n/" + base + ".qm",
      QCoreApplication::applicationDirPath() + "/../share/OpenROM/i18n/" + base + ".qm"};
  if (locale != "en") {
    for (const QString& path : candidates) {
      if (m_translator.load(path)) {
        qApp->installTranslator(&m_translator);
        m_translatorLoaded = true;
        break;
      }
    }
  }
  const Qt::LayoutDirection direction =
      locale == "ar" ? Qt::RightToLeft : Qt::LeftToRight;
  qApp->setLayoutDirection(direction);
  setLayoutDirection(direction);
  if (m_localeSelector) {
    const int index = m_localeSelector->findData(locale);
    if (index >= 0 && m_localeSelector->currentIndex() != index) {
      const QSignalBlocker blocker(m_localeSelector);
      m_localeSelector->setCurrentIndex(index);
    }
    if (m_settingsPage) {
      if (auto* selector = m_settingsPage->findChild<QComboBox*>(
              QStringLiteral("settingsLocaleSelector"))) {
        const int index = selector->findData(locale);
        if (index >= 0 && selector->currentIndex() != index) {
          const QSignalBlocker blocker(selector);
          selector->setCurrentIndex(index);
        }
      }
    }
  }
  retranslateUi();
  if (m_pluginHub) m_pluginHub->retranslateUi();
  if (m_settingsPage) m_settingsPage->retranslateUi();
}

QWidget* MainWindow::createSettingsPage() {
  auto* page = new SettingsPage(m_themeEngine, m_locale, m_currentSkinPath, m_pages);
  connect(page, &SettingsPage::localeChanged,
          this, [this](const QString& locale) { setLocale(locale); });
  connect(page, &SettingsPage::themeChanged, this, [this](const QString& theme) {
    m_currentSkinPath.clear();
    const int index = m_themeSelector->findText(theme);
    if (index >= 0) m_themeSelector->setCurrentIndex(index);
    applyTheme(theme);
  });
  connect(page, &SettingsPage::skinImported, this, [this](const QString& path) {
    m_currentSkinPath = path;
    applyTheme(m_themeSelector->currentText());
  });
  connect(page, &SettingsPage::defaultTogglesChanged, this,
          [this](bool simd, bool verifyAfter, bool deleteSource) {
            const QSignalBlocker simdBlocker(m_simdToggle);
            const QSignalBlocker verifyBlocker(m_verifyToggle);
            const QSignalBlocker deleteBlocker(m_deleteToggle);
            m_simdToggle->setChecked(simd);
            m_verifyToggle->setChecked(verifyAfter);
            m_deleteToggle->setChecked(deleteSource);
          });
  connect(page, &SettingsPage::onlinePreferencesChanged, this,
          [this](bool retroAchievements, bool hasheous, const QString& username,
                 const QString& apiKey) {
            m_raEnabled = retroAchievements;
            m_hasheousEnabled = hasheous;
            m_raUsername = username;
            m_raApiKey = apiKey;
          });
  return page;
}

void MainWindow::handleDeepLink(const QString& urlText) {
  const QUrl url(urlText);
  if (url.scheme().compare(QStringLiteral("openrom"), Qt::CaseInsensitive) != 0)
    return;
  QString pluginId;
  if (url.host().compare(QStringLiteral("plugin"), Qt::CaseInsensitive) == 0) {
    pluginId = url.path().mid(1);
  } else {
    pluginId = url.host();
  }
  if (pluginId.isEmpty()) return;
  m_pages->setCurrentWidget(m_pluginHub);
  m_pluginHub->installById(pluginId);
}

void MainWindow::applyTheme(const QString& preset) {
  if (!m_currentSkinPath.isEmpty()) {
    try {
      qApp->setStyleSheet(
          m_themeEngine->loadSkin(m_currentSkinPath, m_wallpaperToggle->isChecked()));
      return;
    } catch (const std::exception& error) {
      m_log->appendPlainText(QString::fromUtf8(error.what()));
      m_currentSkinPath.clear();
    }
  }
  qApp->setStyleSheet(m_themeEngine->builtInQss(preset));
}

void MainWindow::importSkin() {
  const QString path = QFileDialog::getOpenFileName(
      this, text("Import skin"), QString(), text("OpenROM skin (*.orskin)"));
  if (path.isEmpty()) return;
  try {
    m_currentSkinPath = path;
    QSettings().setValue(QStringLiteral("ui/skinPath"), path);
    if (m_settingsPage) m_settingsPage->setSkinPath(path);
    qApp->setStyleSheet(
        m_themeEngine->loadSkin(path, m_wallpaperToggle->isChecked()));
    m_log->appendPlainText(text("Skin applied: ") + path);
  } catch (const std::exception& error) {
    m_currentSkinPath.clear();
    QMessageBox::warning(this, text("Could not load skin"),
                         QString::fromUtf8(error.what()));
  }
}

void MainWindow::appendPaths(const QStringList& paths) {
  for (const QString& path : paths) {
    const QFileInfo info(path);
    if (!info.exists() || !info.isReadable()) {
      const bool flatpak = QFileInfo(QStringLiteral("/.flatpak-info")).exists();
      QMessageBox::warning(
          this, text("Path is not readable"),
          flatpak ? text("The Flatpak sandbox cannot read this path. Grant "
                         "filesystem access to the folder and try again.")
                  : text("OpenROM cannot read this path: ") + path);
      continue;
    }
    if (!m_paths.contains(info.absoluteFilePath())) {
      m_paths.append(info.absoluteFilePath());
      m_fileList->addItem(info.absoluteFilePath());
    }
  }
}

void MainWindow::browseFiles() {
  appendPaths(QFileDialog::getOpenFileNames(
      this, text("Select ROM files"), QString(),
      text("ROM files (*.iso *.bin *.cue *.chd *.cso *.zso *.gdi *.cdi *.rvz *.wbfs);;All files (*)")));
}

void MainWindow::browseFolder() {
  const QString folder = QFileDialog::getExistingDirectory(this, text("Select ROM folder"));
  if (!folder.isEmpty()) appendPaths({folder});
}

void MainWindow::startConversion() {
  if (m_thread || m_paths.isEmpty()) return;
  ConversionSettings settings;
  settings.outputDirectory = m_outputLabel->text();
  settings.targetFormat = m_formatSelector->currentText();
  settings.preset = m_presetSelector->currentData().toString();
  settings.simd = m_simdToggle->isChecked();
  settings.verifyAfter = m_verifyToggle->isChecked();
  settings.deleteSource = m_deleteToggle->isChecked();
  m_progress->setValue(0);
  m_convertButton->setEnabled(false);
  m_thread = new QThread(this);
  auto* worker = new ConversionWorker(m_paths, settings);
  worker->moveToThread(m_thread);
  connect(m_thread, &QThread::started, worker, &ConversionWorker::run);
  connect(worker, &ConversionWorker::progressChanged, m_progress,
          [this](double percent) { m_progress->setValue(qBound(0, int(percent), 100)); });
  connect(worker, &ConversionWorker::logMessage, m_log,
          &QPlainTextEdit::appendPlainText);
  connect(worker, &ConversionWorker::finished, this,
          [this](bool success, const QString& message) {
            m_log->appendPlainText(message);
            if (!success) QMessageBox::warning(this, text("Conversion"), message);
            m_convertButton->setEnabled(true);
          });
  connect(worker, &ConversionWorker::finished, m_thread, &QThread::quit);
  connect(m_thread, &QThread::finished, worker, &QObject::deleteLater);
  connect(m_thread, &QThread::finished, m_thread, &QObject::deleteLater);
  connect(m_thread, &QThread::finished, this, [this] { m_thread = nullptr; });
  m_thread->start();
}

void MainWindow::dragEnterEvent(QDragEnterEvent* event) {
  if (event->mimeData()->hasUrls()) event->acceptProposedAction();
}

void MainWindow::dropEvent(QDropEvent* event) {
  QStringList paths;
  for (const QUrl& url : event->mimeData()->urls())
    if (url.isLocalFile()) paths.append(url.toLocalFile());
  appendPaths(paths);
  event->acceptProposedAction();
}
