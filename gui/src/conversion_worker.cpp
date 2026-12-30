#include "conversion_worker.h"

#include <QDir>
#include <QDirIterator>
#include <QFileInfo>

ConversionWorker::ConversionWorker(QStringList paths, ConversionSettings settings)
    : m_paths(std::move(paths)), m_settings(std::move(settings)) {}

void ConversionWorker::publishProgress(double percent) {
  if (percent - m_lastProgress >= 0.4 || m_progressTimer.elapsed() >= 75 ||
      percent >= 100.0) {
    m_lastProgress = percent;
    m_progressTimer.restart();
    emit progressChanged(percent);
  }
}

void ConversionWorker::emitLog(const QString& message) {
  m_logBuffer.append(message);
  if (m_logBuffer.size() >= 120 || m_logTimer.elapsed() >= 100) flushLogs();
}

void ConversionWorker::flushLogs() {
  if (m_logBuffer.isEmpty()) return;
  const QString chunk = m_logBuffer.join(QLatin1Char('\n'));
  m_logBuffer.clear();
  m_logTimer.restart();
  emit logMessage(chunk);
}

void ConversionWorker::run() {
  m_progressTimer.start();
  m_logTimer.start();
  CoreBridge core;
  connect(&core, &CoreBridge::logMessage, this, &ConversionWorker::emitLog);
  QStringList files;
  const QStringList supported = {"iso", "bin", "cue", "chd", "cso", "zso",
                                 "gdi", "cdi", "rvz", "wbfs"};
  for (const QString& path : m_paths) {
    const QFileInfo info(path);
    if (info.isDir()) {
      QDirIterator iterator(path, QDir::Files, QDirIterator::Subdirectories);
      while (iterator.hasNext()) {
        const QString file = iterator.next();
        if (supported.contains(QFileInfo(file).suffix().toLower()))
          files.append(file);
      }
    } else {
      files.append(path);
    }
  }
  if (files.isEmpty()) {
    emit finished(false, tr("No supported ROM files were found."));
    return;
  }

  m_fileCount = files.size();
  connect(&core, &CoreBridge::progressChanged, this, [this](double percent) {
    publishProgress((m_currentIndex * 100.0 + percent) / m_fileCount);
  });
  for (int i = 0; i < files.size(); ++i) {
    m_currentIndex = i;
    const QString& path = files.at(i);
    DetectedRom detected;
    QString error;
    if (!core.detect(path, &detected, &error)) {
      emitLog(tr("Skipped %1: %2").arg(path, error));
      continue;
    }
    QString target = m_settings.targetFormat;
    if (m_settings.preset != QStringLiteral("manual")) {
      QString presetTarget;
      if (core.presetPlan(m_settings.preset, detected.platform, detected.format,
                          &presetTarget, &error) &&
          presetTarget != QStringLiteral("AUTO"))
        target = presetTarget;
    }
    ConversionSettings settings = m_settings;
    settings.targetFormat = target;
    emitLog(tr("Detecting %1: %2 / %3").arg(path, detected.platform,
                                            detected.format));
    if (!core.convert(path, settings, &error))
      emitLog(tr("Failed %1: %2").arg(path, error));
  }
  flushLogs();
  emit progressChanged(100.0);
  emit finished(true, tr("Conversion queue finished."));
}
