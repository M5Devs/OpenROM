#pragma once

#include <QList>
#include <QMainWindow>
#include <QStringList>
#include <QTranslator>

#include "openrom.h"
#include "ui_icons.h"

#include <atomic>
#include <functional>

class QButtonGroup;
class QCheckBox;
class QComboBox;
class QFrame;
class QLabel;
class QListWidget;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class QStackedWidget;
class QThread;
class QTimer;
class ThemeEngine;
class QWidget;
class AboutPage;
class PluginHubPage;
class SettingsPage;

class MainWindow : public QMainWindow {
  Q_OBJECT
 public:
  explicit MainWindow(QString initialLocale, QWidget* parent = nullptr);
  ~MainWindow() override;
  void handleDeepLink(const QString& url);
  void addPatchQueuePaths(const QStringList& paths);

 protected:
  void dragEnterEvent(QDragEnterEvent* event) override;
  void dropEvent(QDropEvent* event) override;

 private:
  void buildUi();
  void retranslateUi();
  void setLocale(const QString& locale);
  void appendPaths(const QStringList& paths);
  void removePath(const QString& path);
  QWidget* createRomCard(const QString& path);
  void browseFiles();
  void browseFolder();
  void startConversion();
  void setActivePage(int index);
  void cycleTheme();
  void updateEmptyState();
  void updateConvertState();
  void updateThemeChrome();
  void queueLog(const QString& message);
  void flushLogBuffer();
  void scheduleProgress(int percent);
  void flushProgress();
  void runOperation(std::function<QString()> operation,
                    QPlainTextEdit* output = nullptr,
                    std::function<void(bool, const QString&)> completion = {},
                    bool reportResult = true);
  QWidget* createToolsPage();
  QWidget* createSyncPage();
  QWidget* createPatcherPage();
  QWidget* createSettingsPage();
  void appendOperationResult(bool success, const QString& message);
  static void watchLogCallback(const char* line, void* context);
  void applyTheme(const QString& preset);
  void importSkin();

  QString m_locale;
  QTranslator m_translator;
  bool m_translatorLoaded = false;
  std::atomic<OpenRomWatchHandle> m_watchHandle{0};
  QString m_currentSkinPath;
  QStringList m_paths;
  ThemeEngine* m_themeEngine;
  QThread* m_thread = nullptr;
  QThread* m_operationThread = nullptr;
  QFrame* m_sidebar = nullptr;
  QFrame* m_header = nullptr;
  QLabel* m_sidebarBrand = nullptr;
  QLabel* m_headerBrand = nullptr;
  QLabel* m_brandTitle = nullptr;
  QLabel* m_brandSubtitle = nullptr;
  QStackedWidget* m_pages = nullptr;
  AboutPage* m_aboutPage = nullptr;
  QLabel* m_title = nullptr;
  QLabel* m_dropHint = nullptr;
  QLabel* m_dropSubHint = nullptr;
  QLabel* m_mascot = nullptr;
  QLabel* m_outputLabel = nullptr;
  QLabel* m_presetLabel = nullptr;
  QLabel* m_formatLabel = nullptr;
  QLabel* m_outputTitle = nullptr;
  QPushButton* m_converterNav = nullptr;
  QPushButton* m_toolsNav = nullptr;
  QPushButton* m_syncNav = nullptr;
  QPushButton* m_patcherNav = nullptr;
  QPushButton* m_pluginsNav = nullptr;
  QPushButton* m_settingsNav = nullptr;
  QPushButton* m_themeQuickButton = nullptr;
  QPushButton* m_aboutButton = nullptr;
  QPushButton* m_dropZone = nullptr;
  QPushButton* m_importThemeButton = nullptr;
  QPushButton* m_clearButton = nullptr;
  QPushButton* m_outputBrowseButton = nullptr;
  QListWidget* m_fileList = nullptr;
  QListWidget* m_patchQueue = nullptr;
  QComboBox* m_localeSelector = nullptr;
  QComboBox* m_presetSelector = nullptr;
  QComboBox* m_formatSelector = nullptr;
  QComboBox* m_themeSelector = nullptr;
  QCheckBox* m_simdToggle = nullptr;
  QCheckBox* m_verifyToggle = nullptr;
  QCheckBox* m_deleteToggle = nullptr;
  QCheckBox* m_wallpaperToggle = nullptr;
  QCheckBox* m_logToggle = nullptr;
  QPlainTextEdit* m_log = nullptr;
  QProgressBar* m_progress = nullptr;
  QPushButton* m_browseButton = nullptr;
  QPushButton* m_folderButton = nullptr;
  QPushButton* m_convertButton = nullptr;
  QButtonGroup* m_navGroup = nullptr;
  QList<QPushButton*> m_navButtons;
  QList<NavIcon> m_navIcons;
  QTimer* m_progressThrottle = nullptr;
  QTimer* m_logThrottle = nullptr;
  int m_pendingProgress = 0;
  QStringList m_logBuffer;
  PluginHubPage* m_pluginHub = nullptr;
  SettingsPage* m_settingsPage = nullptr;
  QString m_pluginsDirectory;
  QString m_raUsername;
  QString m_raApiKey;
  bool m_raEnabled = false;
  bool m_hasheousEnabled = false;
};
