#include "main_window.h"

#include "about_page.h"
#include "conversion_worker.h"
#include "operation_worker.h"
#include "plugin_hub_page.h"
#include "settings_page.h"
#include "theme_engine.h"

#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QCoreApplication>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QLocale>
#include <QMessageBox>
#include <QMimeData>
#include <QPlainTextEdit>
#include <QPixmap>
#include <QSettings>
#include <QStandardPaths>
#include <QProgressBar>
#include <QPushButton>
#include <QLineEdit>
#include <QStackedWidget>
#include <QSignalBlocker>
#include <QSizePolicy>
#include <QStatusBar>
#include <QStyle>
#include <QThread>
#include <QTimer>
#include <QTextEdit>
#include <QListWidgetItem>
#include <QToolButton>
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

QString compactPlatformLabel(const QString& platform) {
  const QString value = platform.trimmed().toLower();
  if (value.contains(QStringLiteral("playstation 2")) ||
      value.contains(QStringLiteral("ps2"))) return QStringLiteral("PS2");
  if (value.contains(QStringLiteral("playstation 3")) ||
      value.contains(QStringLiteral("ps3"))) return QStringLiteral("PS3");
  if (value.contains(QStringLiteral("playstation portable")) ||
      value.contains(QStringLiteral("psp"))) return QStringLiteral("PSP");
  if (value.contains(QStringLiteral("playstation")) ||
      value.contains(QStringLiteral("ps1"))) return QStringLiteral("PS1");
  if (value.contains(QStringLiteral("gamecube")) ||
      value.contains(QStringLiteral("gc"))) return QStringLiteral("GC");
  if (value.contains(QStringLiteral("wii u"))) return QStringLiteral("WiiU");
  if (value.contains(QStringLiteral("wii"))) return QStringLiteral("Wii");
  if (value.contains(QStringLiteral("dreamcast"))) return QStringLiteral("DC");
  if (value.contains(QStringLiteral("saturn"))) return QStringLiteral("SAT");
  if (value.contains(QStringLiteral("mega drive")) ||
      value.contains(QStringLiteral("genesis"))) return QStringLiteral("GEN");
  if (value.contains(QStringLiteral("super nintendo")) ||
      value.contains(QStringLiteral("snes"))) return QStringLiteral("SNES");
  if (value.contains(QStringLiteral("nintendo 64")) ||
      value.contains(QStringLiteral("n64"))) return QStringLiteral("N64");
  if (value.contains(QStringLiteral("game boy advance")) ||
      value.contains(QStringLiteral("gba"))) return QStringLiteral("GBA");
  if (value.contains(QStringLiteral("nintendo ds")) ||
      value.contains(QStringLiteral("nds"))) return QStringLiteral("NDS");
  if (value.contains(QStringLiteral("xbox"))) return QStringLiteral("Xbox");
  if (value.isEmpty() || value == QStringLiteral("unknown"))
    return QStringLiteral("ROM");
  return platform.trimmed().left(5).toUpper();
}

QString compactSizeLabel(const OpenRomFileInfo& info, const QString& path) {
  if (info.size_str[0]) return QString::fromUtf8(info.size_str);
  const qint64 bytes = info.size_bytes > 0 ? info.size_bytes
                                           : QFileInfo(path).size();
  return QLocale().formattedDataSize(bytes, 1, QLocale::DataSizeTraditionalFormat);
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
  resize(1180, 760);
  setMinimumSize(980, 640);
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

  m_sidebar = new QFrame(root);
  m_sidebar->setObjectName(QStringLiteral("sidebar"));
  m_sidebar->setFixedWidth(64);
  auto* side = new QVBoxLayout(m_sidebar);
  side->setContentsMargins(8, 12, 8, 12);
  side->setSpacing(6);

  m_sidebarBrand = new QLabel(m_sidebar);
  m_sidebarBrand->setObjectName(QStringLiteral("brandMark"));
  m_sidebarBrand->setFixedSize(40, 40);
  m_sidebarBrand->setAlignment(Qt::AlignCenter);
  side->addWidget(m_sidebarBrand, 0, Qt::AlignHCenter);
  side->addSpacing(6);

  m_navGroup = new QButtonGroup(this);
  m_navGroup->setExclusive(true);
  const auto addNav = [&](NavIcon kind, QPushButton*& button) {
    button = new QPushButton(m_sidebar);
    button->setObjectName(QStringLiteral("navButton"));
    button->setCheckable(true);
    button->setFixedSize(44, 44);
    button->setIconSize(QSize(20, 20));
    button->setCursor(Qt::PointingHandCursor);
    button->setFocusPolicy(Qt::NoFocus);
    m_navGroup->addButton(button, m_navButtons.size());
    m_navButtons.append(button);
    m_navIcons.append(kind);
    side->addWidget(button, 0, Qt::AlignHCenter);
  };
  addNav(NavIcon::Converter, m_converterNav);
  addNav(NavIcon::Tools, m_toolsNav);
  addNav(NavIcon::Sync, m_syncNav);
  addNav(NavIcon::Patcher, m_patcherNav);
  addNav(NavIcon::Plugins, m_pluginsNav);
  addNav(NavIcon::Settings, m_settingsNav);
  side->addStretch(1);

  m_themeQuickButton = new QPushButton(m_sidebar);
  m_themeQuickButton->setObjectName(QStringLiteral("navButton"));
  m_themeQuickButton->setFixedSize(44, 44);
  m_themeQuickButton->setIconSize(QSize(20, 20));
  m_themeQuickButton->setCursor(Qt::PointingHandCursor);
  m_themeQuickButton->setFocusPolicy(Qt::NoFocus);
  side->addWidget(m_themeQuickButton, 0, Qt::AlignHCenter);
  m_aboutButton = new QPushButton(m_sidebar);
  m_aboutButton->setObjectName(QStringLiteral("navButton"));
  m_aboutButton->setCheckable(true);
  m_aboutButton->setFixedSize(44, 44);
  m_aboutButton->setIconSize(QSize(20, 20));
  m_aboutButton->setCursor(Qt::PointingHandCursor);
  m_aboutButton->setFocusPolicy(Qt::NoFocus);
  side->addWidget(m_aboutButton, 0, Qt::AlignHCenter);

  const QSettings settings;
  m_localeSelector = new QComboBox(m_sidebar);
  m_localeSelector->setObjectName(QStringLiteral("mainLocaleSelector"));
  const QList<QPair<QString, QString>> locales = {
      {"English", "en"}, {"العربية", "ar"}, {"Deutsch", "de"},
      {"Español", "es"}, {"Français", "fr"}, {"Italiano", "it"},
      {"日本語", "ja"}, {"Português", "pt"}, {"Русский", "ru"},
      {"Türkçe", "tr"}, {"简体中文", "zh"}, {"繁體中文", "zh_TW"}};
  for (const auto& locale : locales)
    m_localeSelector->addItem(locale.first, locale.second);
  m_localeSelector->hide();
  m_themeSelector = new QComboBox(m_sidebar);
  m_themeSelector->addItems({"Gaming", "Cyberpunk", "Terminal", "Minimal"});
  m_themeSelector->setCurrentText(settings.value(QStringLiteral("ui/theme"),
                                                  QStringLiteral("Gaming")).toString());
  m_themeSelector->hide();
  m_importThemeButton = new QPushButton(m_sidebar);
  m_importThemeButton->hide();
  m_wallpaperToggle = new QCheckBox(text("Enable wallpaper"), m_sidebar);
  m_wallpaperToggle->setToolTip(text("Disabled by default for low-end PCs."));
  m_wallpaperToggle->setChecked(
      settings.value(QStringLiteral("ui/wallpaperEnabled"), false).toBool());
  m_wallpaperToggle->hide();

  auto* content = new QFrame(root);
  content->setObjectName(QStringLiteral("content"));
  auto* contentLayout = new QVBoxLayout(content);
  contentLayout->setContentsMargins(0, 0, 0, 0);
  contentLayout->setSpacing(0);

  m_header = new QFrame(content);
  m_header->setObjectName(QStringLiteral("header"));
  m_header->setFixedHeight(74);
  auto* header = new QHBoxLayout(m_header);
  header->setContentsMargins(22, 10, 22, 10);
  header->setSpacing(10);
  m_headerBrand = new QLabel(m_header);
  m_headerBrand->setFixedSize(32, 32);
  m_headerBrand->setAlignment(Qt::AlignCenter);
  header->addWidget(m_headerBrand);
  auto* brandText = new QVBoxLayout;
  brandText->setSpacing(0);
  m_brandTitle = new QLabel(m_header);
  m_brandTitle->setObjectName(QStringLiteral("brandTitle"));
  m_brandSubtitle = new QLabel(m_header);
  m_brandSubtitle->setObjectName(QStringLiteral("brandSubtitle"));
  brandText->addWidget(m_brandTitle);
  brandText->addWidget(m_brandSubtitle);
  header->addLayout(brandText);
  header->addStretch(1);

  m_presetLabel = new QLabel(m_header);
  m_presetLabel->setObjectName(QStringLiteral("mutedLabel"));
  m_presetSelector = new QComboBox(m_header);
  m_presetSelector->setObjectName(QStringLiteral("presetSelector"));
  m_presetSelector->setMinimumWidth(132);
  m_presetSelector->addItem(text("Manual"), "manual");
  m_presetSelector->addItem("PCSX2", "pcsx2");
  m_presetSelector->addItem("DuckStation", "duckstation");
  m_presetSelector->addItem("PPSSPP", "ppsspp");
  m_presetSelector->addItem("Dolphin", "dolphin");
  m_presetSelector->addItem("EmuDeck", "emudeck");
  m_presetSelector->addItem("RetroDECK", "retrodeck");
  m_presetSelector->addItem("Batocera", "batocera");
  header->addWidget(m_presetLabel);
  header->addWidget(m_presetSelector);
  m_formatLabel = new QLabel(m_header);
  m_formatLabel->setObjectName(QStringLiteral("mutedLabel"));
  m_formatSelector = new QComboBox(m_header);
  m_formatSelector->setObjectName(QStringLiteral("formatSelector"));
  m_formatSelector->setMinimumWidth(104);
  m_formatSelector->addItems({"CHD", "CSO", "ZSO", "RVZ", "ISO", "CISO",
                              "WBFS", "GCZ", "NKit.ISO"});
  header->addWidget(m_formatLabel);
  header->addWidget(m_formatSelector);

  m_browseButton = new QPushButton(m_header);
  m_browseButton->setObjectName(QStringLiteral("secondaryButton"));
  m_browseButton->setMinimumHeight(38);
  m_convertButton = new QPushButton(m_header);
  m_convertButton->setObjectName(QStringLiteral("primaryButton"));
  m_convertButton->setMinimumWidth(118);
  m_convertButton->setMinimumHeight(38);
  QFont ctaFont = m_convertButton->font();
  ctaFont.setBold(true);
  ctaFont.setCapitalization(QFont::AllUppercase);
  m_convertButton->setFont(ctaFont);
  header->addWidget(m_browseButton);
  header->addWidget(m_convertButton);
  contentLayout->addWidget(m_header);

  m_pages = new QStackedWidget(content);
  m_pages->setObjectName(QStringLiteral("mainPages"));
  contentLayout->addWidget(m_pages, 1);

  auto* converterPage = new QWidget(m_pages);
  auto* layout = new QVBoxLayout(converterPage);
  layout->setContentsMargins(26, 18, 26, 20);
  layout->setSpacing(14);
  m_title = new QLabel(converterPage);
  m_title->setObjectName(QStringLiteral("pageTitle"));
  layout->addWidget(m_title);

  m_dropZone = new QPushButton(converterPage);
  m_dropZone->setObjectName(QStringLiteral("dropZone"));
  m_dropZone->setMinimumHeight(220);
  m_dropZone->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
  m_dropZone->setCursor(Qt::PointingHandCursor);
  m_dropZone->setFocusPolicy(Qt::NoFocus);
  auto* drop = new QVBoxLayout(m_dropZone);
  drop->setContentsMargins(24, 18, 24, 18);
  drop->setSpacing(6);
  drop->setAlignment(Qt::AlignCenter);
  m_mascot = new QLabel(m_dropZone);
  m_mascot->setObjectName(QStringLiteral("mascot"));
  m_mascot->setAttribute(Qt::WA_TransparentForMouseEvents);
  m_mascot->setFixedSize(96, 96);
  m_mascot->setAlignment(Qt::AlignCenter);
  m_mascot->setPixmap(QPixmap(QStringLiteral(":/openrom.png"))
                          .scaled(96, 96, Qt::KeepAspectRatio,
                                  Qt::SmoothTransformation));
  m_dropHint = new QLabel(m_dropZone);
  m_dropHint->setObjectName(QStringLiteral("dropHint"));
  m_dropHint->setAttribute(Qt::WA_TransparentForMouseEvents);
  m_dropHint->setAlignment(Qt::AlignCenter);
  m_dropSubHint = new QLabel(m_dropZone);
  m_dropSubHint->setObjectName(QStringLiteral("dropSubHint"));
  m_dropSubHint->setAttribute(Qt::WA_TransparentForMouseEvents);
  m_dropSubHint->setAlignment(Qt::AlignCenter);
  drop->addWidget(m_mascot, 0, Qt::AlignHCenter);
  drop->addWidget(m_dropHint);
  drop->addWidget(m_dropSubHint);
  layout->addWidget(m_dropZone, 1);

  m_fileList = new QListWidget(converterPage);
  m_fileList->setObjectName(QStringLiteral("romList"));
  m_fileList->setMinimumHeight(180);
  m_fileList->setVisible(false);
  m_fileList->setFrameShape(QFrame::NoFrame);
  m_fileList->setSelectionMode(QAbstractItemView::NoSelection);
  m_fileList->setFocusPolicy(Qt::NoFocus);
  m_fileList->setSpacing(6);
  m_fileList->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
  layout->addWidget(m_fileList, 1);

  auto* browseRow = new QHBoxLayout;
  m_folderButton = new QPushButton(converterPage);
  m_folderButton->setObjectName(QStringLiteral("secondaryButton"));
  m_clearButton = new QPushButton(converterPage);
  m_clearButton->setObjectName(QStringLiteral("ghostButton"));
  browseRow->addWidget(m_folderButton);
  browseRow->addStretch(1);
  browseRow->addWidget(m_clearButton);
  layout->addLayout(browseRow);

  auto* optionsCard = new QFrame(converterPage);
  optionsCard->setObjectName(QStringLiteral("card"));
  auto* optionsLayout = new QVBoxLayout(optionsCard);
  optionsLayout->setContentsMargins(16, 14, 16, 14);
  optionsLayout->setSpacing(12);
  auto* toggles = new QHBoxLayout;
  m_simdToggle = new QCheckBox(text("SIMD mode"), optionsCard);
  m_simdToggle->setObjectName(QStringLiteral("simdToggle"));
  m_verifyToggle = new QCheckBox(text("Verify after conversion"), optionsCard);
  m_verifyToggle->setObjectName(QStringLiteral("verifyToggle"));
  m_deleteToggle = new QCheckBox(text("Delete source after conversion"), optionsCard);
  m_deleteToggle->setObjectName(QStringLiteral("deleteToggle"));
  m_simdToggle->setChecked(settings.value(QStringLiteral("conversion/simd"), false).toBool());
  m_verifyToggle->setChecked(settings.value(QStringLiteral("conversion/verifyAfter"), false).toBool());
  m_deleteToggle->setChecked(settings.value(QStringLiteral("conversion/deleteSource"), false).toBool());
  toggles->addWidget(m_simdToggle);
  toggles->addWidget(m_verifyToggle);
  toggles->addWidget(m_deleteToggle);
  toggles->addStretch(1);
  optionsLayout->addLayout(toggles);

  auto* outputRow = new QHBoxLayout;
  m_outputTitle = new QLabel(optionsCard);
  m_outputTitle->setObjectName(QStringLiteral("sectionTitle"));
  m_outputLabel = new QLabel(QDir::homePath() + QStringLiteral("/OpenROM"), optionsCard);
  m_outputLabel->setObjectName(QStringLiteral("mutedLabel"));
  m_outputLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
  m_outputBrowseButton = new QPushButton(optionsCard);
  m_outputBrowseButton->setObjectName(QStringLiteral("secondaryButton"));
  outputRow->addWidget(m_outputTitle);
  outputRow->addWidget(m_outputLabel, 1);
  outputRow->addWidget(m_outputBrowseButton);
  optionsLayout->addLayout(outputRow);

  m_progress = new QProgressBar(optionsCard);
  m_progress->setObjectName(QStringLiteral("conversionProgress"));
  m_progress->setRange(0, 100);
  m_progress->setValue(0);
  m_progress->setTextVisible(false);
  optionsLayout->addWidget(m_progress);
  auto* bottom = new QHBoxLayout;
  m_logToggle = new QCheckBox(text("Show terminal log"), optionsCard);
  m_logToggle->setObjectName(QStringLiteral("logToggle"));
  bottom->addWidget(m_logToggle);
  bottom->addStretch(1);
  optionsLayout->addLayout(bottom);
  layout->addWidget(optionsCard);

  m_log = new QPlainTextEdit(converterPage);
  m_log->setObjectName(QStringLiteral("conversionLog"));
  m_log->setReadOnly(true);
  m_log->setMaximumBlockCount(2000);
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
  m_aboutPage = new AboutPage(m_pages);
  m_navGroup->addButton(m_aboutButton, m_pages->count());
  m_pages->addWidget(m_aboutPage);

  shell->addWidget(m_sidebar);
  shell->addWidget(content, 1);
  setCentralWidget(root);

  connect(m_browseButton, &QPushButton::clicked, this, &MainWindow::browseFiles);
  connect(m_dropZone, &QPushButton::clicked, this, &MainWindow::browseFiles);
  connect(m_folderButton, &QPushButton::clicked, this, &MainWindow::browseFolder);
  connect(m_clearButton, &QPushButton::clicked, this, [this] {
    m_paths.clear();
    m_fileList->clear();
    m_progress->setValue(0);
    updateEmptyState();
  });
  connect(m_outputBrowseButton, &QPushButton::clicked, this, [this] {
    const QString dir = QFileDialog::getExistingDirectory(this, text("Output folder"),
                                                           m_outputLabel->text());
    if (!dir.isEmpty()) m_outputLabel->setText(dir);
  });
  connect(m_convertButton, &QPushButton::clicked, this, &MainWindow::startConversion);
  connect(m_navGroup, QOverload<int>::of(&QButtonGroup::idClicked),
          this, &MainWindow::setActivePage);
  connect(m_pages, &QStackedWidget::currentChanged, this, [this](int index) {
    if (index >= 0 && index < m_navButtons.size()) {
      const QSignalBlocker blocker(m_navGroup);
      m_navButtons[index]->setChecked(true);
    }
  });
  connect(m_themeQuickButton, &QPushButton::clicked, this, &MainWindow::cycleTheme);
  connect(m_aboutButton, &QPushButton::clicked, this, [this] {
    if (m_aboutPage) setActivePage(m_pages->indexOf(m_aboutPage));
  });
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

  m_progressThrottle = new QTimer(this);
  m_progressThrottle->setSingleShot(true);
  m_progressThrottle->setInterval(80);
  connect(m_progressThrottle, &QTimer::timeout, this, &MainWindow::flushProgress);
  m_logThrottle = new QTimer(this);
  m_logThrottle->setSingleShot(true);
  m_logThrottle->setInterval(100);
  connect(m_logThrottle, &QTimer::timeout, this, &MainWindow::flushLogBuffer);

  m_converterNav->setChecked(true);
  retranslateUi();
  updateEmptyState();
}

void MainWindow::retranslateUi() {
  if (!m_converterNav) return;
  m_converterNav->setToolTip(text("Converter"));
  m_toolsNav->setToolTip(text("Tools"));
  m_syncNav->setToolTip(text("Handheld Sync"));
  m_patcherNav->setToolTip(text("ROM Patcher"));
  m_pluginsNav->setToolTip(text("Plugins"));
  m_settingsNav->setToolTip(text("Settings"));
  m_themeQuickButton->setToolTip(text("Theme"));
  m_aboutButton->setToolTip(text("About"));
  m_brandTitle->setText(text("OpenROM"));
  m_brandSubtitle->setText(text("Universal ROM Conversion Suite"));
  m_title->setText(text("Converter"));
  m_dropHint->setText(text("Drag & Drop ROM files here"));
  m_dropSubHint->setText(text("or Click to browse"));
  m_browseButton->setText(QStringLiteral("+ ") + text("Browse"));
  m_folderButton->setText(text("Browse folder…"));
  m_clearButton->setText(text("Clear list"));
  m_presetLabel->setText(text("Preset"));
  m_presetSelector->setItemText(0, text("Manual"));
  m_formatLabel->setText(text("Target format"));
  m_simdToggle->setText(text("SIMD mode"));
  m_verifyToggle->setText(text("Verify after conversion"));
  m_deleteToggle->setText(text("Delete source after conversion"));
  m_outputTitle->setText(text("Output"));
  m_outputBrowseButton->setText(text("Output folder") + QStringLiteral("…"));
  m_logToggle->setText(text("Show terminal log"));
  m_convertButton->setText(text("Convert"));
  if (m_importThemeButton) m_importThemeButton->setText(text("Import .orskin"));
  if (m_wallpaperToggle) {
    m_wallpaperToggle->setText(text("Enable wallpaper"));
    m_wallpaperToggle->setToolTip(text("Disabled by default for low-end PCs."));
  }
}

void MainWindow::runOperation(std::function<QString()> operation,
                              QPlainTextEdit* output,
                              std::function<void(bool, const QString&)> completion,
                              bool reportResult) {
  if (m_operationThread) return;
  m_operationThread = new QThread(this);
  auto* worker = new OperationWorker(std::move(operation));
  worker->moveToThread(m_operationThread);
  connect(m_operationThread, &QThread::started, worker, &OperationWorker::run);
  connect(worker, &OperationWorker::finished, this,
          [this, output, completion, reportResult](bool success, const QString& message) {
            if (reportResult) appendOperationResult(success, message);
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
  queueLog((success ? text("Completed: ") : text("Error: ")) + message);
  flushLogBuffer();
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
    window->queueLog(message);
  }, Qt::QueuedConnection);
}

void MainWindow::setActivePage(int index) {
  if (m_pages && index >= 0 && index < m_pages->count())
    m_pages->setCurrentIndex(index);
}

void MainWindow::cycleTheme() {
  if (!m_themeSelector || m_themeSelector->count() == 0) return;
  const int next = (m_themeSelector->currentIndex() + 1) % m_themeSelector->count();
  m_themeSelector->setCurrentIndex(next);
}

void MainWindow::updateEmptyState() {
  const bool empty = m_paths.isEmpty();
  if (m_dropZone) m_dropZone->setVisible(empty);
  if (m_fileList) m_fileList->setVisible(!empty);
  if (m_clearButton) m_clearButton->setVisible(!empty);
  updateConvertState();
}

void MainWindow::updateConvertState() {
  if (m_convertButton)
    m_convertButton->setEnabled(!m_paths.isEmpty() && m_thread == nullptr);
}

void MainWindow::updateThemeChrome() {
  const ThemeColors colors = m_themeEngine->colors();
  if (m_sidebarBrand)
    m_sidebarBrand->setPixmap(makeHexagonLogo(36, colors.accent, colors.text));
  if (m_headerBrand)
    m_headerBrand->setPixmap(makeHexagonLogo(28, colors.accent, colors.text));
  for (int i = 0; i < m_navButtons.size() && i < m_navIcons.size(); ++i)
    m_navButtons[i]->setIcon(
        makeNavIcon(m_navIcons[i], colors.textMuted, colors.accent));
  if (m_themeQuickButton)
    m_themeQuickButton->setIcon(
        makeNavIcon(NavIcon::Theme, colors.textMuted, colors.accent));
  if (m_aboutButton)
    m_aboutButton->setIcon(
        makeNavIcon(NavIcon::About, colors.textMuted, colors.accent));
  if (m_aboutPage) m_aboutPage->setThemeColors(colors.accent, colors.text);
}

void MainWindow::queueLog(const QString& message) {
  if (!m_log || message.isEmpty()) return;
  m_logBuffer.append(message);
  if (m_logBuffer.size() >= 256) {
    flushLogBuffer();
    return;
  }
  if (m_logThrottle && !m_logThrottle->isActive()) m_logThrottle->start();
}

void MainWindow::flushLogBuffer() {
  if (!m_log || m_logBuffer.isEmpty()) return;
  const QString chunk = m_logBuffer.join(QLatin1Char('\n'));
  m_logBuffer.clear();
  m_log->appendPlainText(chunk);
}

void MainWindow::scheduleProgress(int percent) {
  m_pendingProgress = qBound(0, percent, 100);
  if (!m_progressThrottle) {
    if (m_progress) m_progress->setValue(m_pendingProgress);
    return;
  }
  if (!m_progressThrottle->isActive()) m_progressThrottle->start();
}

void MainWindow::flushProgress() {
  if (m_progress) m_progress->setValue(m_pendingProgress);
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
  if (m_aboutPage) m_aboutPage->retranslateUi();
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
    if (m_operationThread) {
      qApp->setStyleSheet(m_themeEngine->builtInQss(preset));
      updateThemeChrome();
      return;
    }
    const QString skinPath = m_currentSkinPath;
    const bool wallpaper =
        m_wallpaperToggle && m_wallpaperToggle->isChecked();
    runOperation(
        [this, skinPath, wallpaper] {
          return m_themeEngine->loadSkin(skinPath, wallpaper);
        },
        nullptr,
        [this, preset](bool success, const QString& qss) {
          if (success) {
            qApp->setStyleSheet(qss);
            statusBar()->showMessage(text("Skin applied: ") + m_currentSkinPath,
                                     5000);
          } else {
            m_currentSkinPath.clear();
            QSettings().remove(QStringLiteral("ui/skinPath"));
            qApp->setStyleSheet(m_themeEngine->builtInQss(preset));
            queueLog(qss);
            flushLogBuffer();
          }
          updateThemeChrome();
        },
        false);
    return;
  }
  qApp->setStyleSheet(m_themeEngine->builtInQss(preset));
  updateThemeChrome();
}

void MainWindow::importSkin() {
  const QString path = QFileDialog::getOpenFileName(
      this, text("Import skin"), QString(), text("OpenROM skin (*.orskin)"));
  if (path.isEmpty()) return;
  m_currentSkinPath = path;
  QSettings().setValue(QStringLiteral("ui/skinPath"), path);
  if (m_settingsPage) m_settingsPage->setSkinPath(path);
  applyTheme(m_themeSelector->currentText());
}

void MainWindow::appendPaths(const QStringList& paths) {
  for (const QString& path : paths) {
    if (path.isEmpty()) continue;
    const QString absolute = QDir::cleanPath(QFileInfo(path).absoluteFilePath());
    if (m_paths.contains(absolute)) continue;
    m_paths.append(absolute);
    auto* item = new QListWidgetItem;
    item->setData(Qt::UserRole, absolute);
    item->setSizeHint(QSize(0, 76));
    m_fileList->addItem(item);
    m_fileList->setItemWidget(item, createRomCard(absolute));
  }
  updateEmptyState();
}

void MainWindow::removePath(const QString& path) {
  m_paths.removeAll(path);
  for (int i = 0; i < m_fileList->count(); ++i) {
    if (m_fileList->item(i)->data(Qt::UserRole).toString() == path) {
      delete m_fileList->takeItem(i);
      break;
    }
  }
  updateEmptyState();
}

QWidget* MainWindow::createRomCard(const QString& path) {
  const QFileInfo file(path);
  OpenRomFileInfo info{};
  const bool detected = openrom_detect_file(path.toUtf8().constData(), &info) != 0;
  const bool directory = file.isDir();
  const QString format = directory
      ? text("Folder")
      : (detected && info.format[0] ? QString::fromUtf8(info.format)
                                    : file.suffix().toUpper());
  const QString platform = directory
      ? text("Folder")
      : compactPlatformLabel(detected ? QString::fromUtf8(info.platform)
                                      : QString());
  const QString size = directory
      ? QStringLiteral("—")
      : (detected ? compactSizeLabel(info, path)
                  : QLocale().formattedDataSize(
                        file.size(), 1, QLocale::DataSizeTraditionalFormat));

  auto* card = new QFrame;
  card->setObjectName(QStringLiteral("romCard"));
  auto* layout = new QHBoxLayout(card);
  layout->setContentsMargins(12, 10, 10, 10);
  layout->setSpacing(12);

  auto* badge = new QLabel(platform, card);
  badge->setObjectName(QStringLiteral("platformBadge"));
  badge->setAlignment(Qt::AlignCenter);
  badge->setFixedSize(54, 38);
  layout->addWidget(badge, 0, Qt::AlignVCenter);

  auto* textColumn = new QVBoxLayout;
  textColumn->setSpacing(4);
  auto* name = new QLabel(file.fileName().isEmpty() ? path : file.fileName(), card);
  name->setObjectName(QStringLiteral("romCardName"));
  name->setToolTip(path);
  name->setTextInteractionFlags(Qt::TextSelectableByMouse);
  textColumn->addWidget(name);
  auto* metaRow = new QHBoxLayout;
  metaRow->setSpacing(8);
  auto* formatPill = new QLabel(format, card);
  formatPill->setObjectName(QStringLiteral("formatPill"));
  auto* sizeLabel = new QLabel(size, card);
  sizeLabel->setObjectName(QStringLiteral("romCardSize"));
  metaRow->addWidget(formatPill);
  metaRow->addWidget(sizeLabel);
  metaRow->addStretch(1);
  textColumn->addLayout(metaRow);
  layout->addLayout(textColumn, 1);

  auto* remove = new QToolButton(card);
  remove->setObjectName(QStringLiteral("romRemoveButton"));
  remove->setText(QStringLiteral("×"));
  remove->setToolTip(text("Remove"));
  remove->setCursor(Qt::PointingHandCursor);
  remove->setAutoRaise(true);
  connect(remove, &QToolButton::clicked, this,
          [this, path] { removePath(path); });
  layout->addWidget(remove, 0, Qt::AlignVCenter);
  return card;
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
  m_pendingProgress = 0;
  m_progress->setValue(0);
  m_convertButton->setEnabled(false);
  m_thread = new QThread(this);
  auto* worker = new ConversionWorker(m_paths, settings);
  worker->moveToThread(m_thread);
  connect(m_thread, &QThread::started, worker, &ConversionWorker::run);
  connect(worker, &ConversionWorker::progressChanged, this,
          [this](double percent) { scheduleProgress(int(percent)); });
  connect(worker, &ConversionWorker::logMessage, this,
          [this](const QString& message) { queueLog(message); });
  connect(worker, &ConversionWorker::finished, this,
          [this](bool success, const QString& message) {
            flushProgress();
            queueLog(message);
            flushLogBuffer();
            if (!success) QMessageBox::warning(this, text("Conversion"), message);
          });
  connect(worker, &ConversionWorker::finished, m_thread, &QThread::quit);
  connect(m_thread, &QThread::finished, worker, &QObject::deleteLater);
  connect(m_thread, &QThread::finished, m_thread, &QObject::deleteLater);
  connect(m_thread, &QThread::finished, this, [this] {
    m_thread = nullptr;
    updateConvertState();
  });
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
