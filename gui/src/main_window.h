#pragma once

#include <QMainWindow>
#include <QTranslator>

#include "openrom.h"

#include <functional>
#include <atomic>

class QCheckBox;
class QComboBox;
class QLabel;
class QListWidget;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class QStackedWidget;
class QThread;
class ThemeEngine;
class QWidget;
class PluginHubPage;
class SettingsPage;

class MainWindow : public QMainWindow {
  Q_OBJECT
 public:
  explicit MainWindow(QString initialLocale, QWidget* parent = nullptr);
  ~MainWindow() override;
  void handleDeepLink(const QString& url);

 protected:
  void dragEnterEvent(QDragEnterEvent* event) override;
  void dropEvent(QDropEvent* event) override;

 private:
  void buildUi();
  void retranslateUi();
  void setLocale(const QString& locale);
  void appendPaths(const QStringList& paths);
  void browseFiles();
  void browseFolder();
  void startConversion();
  void runOperation(std::function<QString()> operation,
                    QPlainTextEdit* output = nullptr,
                    std::function<void(bool, const QString&)> completion = {});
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
  QStackedWidget* m_pages = nullptr;
  QLabel* m_title = nullptr;
  QLabel* m_dropHint = nullptr;
  QLabel* m_outputLabel = nullptr;
  QLabel* m_languageLabel = nullptr;
  QLabel* m_themeLabel = nullptr;
  QLabel* m_presetLabel = nullptr;
  QLabel* m_formatLabel = nullptr;
  QLabel* m_outputTitle = nullptr;
  QPushButton* m_converterNav = nullptr;
  QPushButton* m_toolsNav = nullptr;
  QPushButton* m_syncNav = nullptr;
  QPushButton* m_patcherNav = nullptr;
  QPushButton* m_pluginsNav = nullptr;
  QPushButton* m_settingsNav = nullptr;
  QPushButton* m_importThemeButton = nullptr;
  QPushButton* m_clearButton = nullptr;
  QPushButton* m_outputBrowseButton = nullptr;
  QListWidget* m_fileList = nullptr;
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
  PluginHubPage* m_pluginHub = nullptr;
  SettingsPage* m_settingsPage = nullptr;
  QString m_pluginsDirectory;
  QString m_raUsername;
  QString m_raApiKey;
  bool m_raEnabled = false;
  bool m_hasheousEnabled = false;
};
