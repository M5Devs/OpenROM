#pragma once

#include "plugin_store.h"

#include <QWidget>
#include <QSet>

#include <functional>

class QButtonGroup;
class QComboBox;
class QCryptographicHash;
class QLabel;
class QListWidget;
class QNetworkAccessManager;
class QNetworkReply;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class QScrollArea;
class QTemporaryFile;
class QThread;
class QLineEdit;

class PluginHubPage : public QWidget {
  Q_OBJECT
 public:
  explicit PluginHubPage(QString pluginsDirectory, QWidget* parent = nullptr);
  ~PluginHubPage() override;

  void refreshInstalled();
  void installById(const QString& pluginId);
  void retranslateUi();

 signals:
  void pluginInstalled(const QString& pluginId);

 private:
  void buildUi();
  void fetchCatalog();
  void setCatalogData(const QByteArray& data);
  void applyFilters();
  void rebuildCategoryPills();
  QWidget* makePluginCard(const PluginStoreEntry& entry);
  void showPluginDetails(const PluginStoreEntry& entry);
  void selectInstalledPlugin(const QString& pluginId);
  void beginDownload(const PluginStoreEntry& entry);
  void finishDownload();
  void runCoreJsonTask(std::function<char*()> task,
                       std::function<void(const QString&)> completion);
  void refreshInstalledList(const QString& selectedId = QString());
  QString m_pluginsDirectory;
  QString m_pendingPluginId;
  QList<PluginStoreEntry> m_catalog;
  QSet<QString> m_installedIds;
  QNetworkAccessManager* m_network = nullptr;
  QNetworkReply* m_catalogReply = nullptr;
  QNetworkReply* m_downloadReply = nullptr;
  QTemporaryFile* m_downloadFile = nullptr;
  QCryptographicHash* m_downloadHash = nullptr;
  qint64 m_downloadBytes = 0;
  const qint64 m_maxDownloadBytes = 128LL * 1024LL * 1024LL;
  PluginStoreEntry m_pendingEntry;
  QThread* m_coreThread = nullptr;
  QLineEdit* m_search = nullptr;
  QComboBox* m_platformFilter = nullptr;
  QButtonGroup* m_categoryGroup = nullptr;
  QWidget* m_categoryPillsHost = nullptr;
  QPushButton* m_allCategoryPill = nullptr;
  QScrollArea* m_storeScroll = nullptr;
  QWidget* m_storeGrid = nullptr;
  QListWidget* m_installedList = nullptr;
  QLabel* m_status = nullptr;
  QPushButton* m_openWebStore = nullptr;
  QPushButton* m_uninstallButton = nullptr;
  QStringList m_categories;
  QString m_category;
  QWidget* m_actionHost = nullptr;
  QPlainTextEdit* m_builderLog = nullptr;
  QLineEdit* m_builderName = nullptr;
  QLineEdit* m_builderId = nullptr;
  QLineEdit* m_builderCategory = nullptr;
  QLineEdit* m_builderPath = nullptr;
};
