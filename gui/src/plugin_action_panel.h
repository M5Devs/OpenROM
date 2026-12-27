#pragma once

#include <QJsonObject>
#include <QWidget>

#include <QHash>
#include <QString>

class QJsonObject;
class QPlainTextEdit;
class QProgressBar;
class QThread;
class QVBoxLayout;

class PluginActionPanel : public QWidget {
  Q_OBJECT
 public:
  PluginActionPanel(QString pluginsDirectory, QString pluginId,
                    QWidget* parent = nullptr);
  ~PluginActionPanel() override;

  bool load(QString* error = nullptr);
  bool loadInspection(const QJsonObject& inspection, QString* error = nullptr);
  QString pluginId() const { return m_pluginId; }

 signals:
  void actionCompleted(const QString& actionId, bool success,
                       const QString& message);

 private:
  void clearUi();
  void runAction(const QString& actionId);
  QJsonObject collectFields(QString* missingField) const;

  QString m_pluginsDirectory;
  QString m_pluginId;
  QJsonObject m_inspection;
  QHash<QString, QWidget*> m_fields;
  QHash<QString, bool> m_requiredFields;
  QVBoxLayout* m_rootLayout = nullptr;
  QPlainTextEdit* m_log = nullptr;
  QProgressBar* m_progress = nullptr;
  QThread* m_thread = nullptr;
};
