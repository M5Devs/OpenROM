#pragma once

#include "core_bridge.h"

#include <QElapsedTimer>
#include <QObject>
#include <QStringList>

class ConversionWorker : public QObject {
  Q_OBJECT
 public:
  ConversionWorker(QStringList paths, ConversionSettings settings);

 public slots:
  void run();

 signals:
  void progressChanged(double percent);
  void logMessage(const QString& message);
  void finished(bool success, const QString& message);

 private:
  void publishProgress(double percent);
  void emitLog(const QString& message);
  void flushLogs();

  QStringList m_paths;
  ConversionSettings m_settings;
  int m_currentIndex = 0;
  int m_fileCount = 0;
  QElapsedTimer m_progressTimer;
  QElapsedTimer m_logTimer;
  double m_lastProgress = -1.0;
  QStringList m_logBuffer;
};
