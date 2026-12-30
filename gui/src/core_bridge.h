#pragma once

#include <QObject>
#include <QByteArray>
#include <QString>
#include <QStringList>

#include "openrom.h"

struct DetectedRom {
  QString path;
  QString format;
  QString platform;
  QString validTargets;
};

struct ConversionSettings {
  QString outputDirectory;
  QString targetFormat;
  QString preset;
  bool verifyAfter = false;
  bool deleteSource = false;
  bool simd = false;
};

class CoreBridge : public QObject {
  Q_OBJECT
 public:
  explicit CoreBridge(QObject* parent = nullptr);

  bool detect(const QString& path, DetectedRom* result, QString* error) const;
  QStringList presets() const;
  bool presetPlan(const QString& preset, const QString& platform,
                  const QString& format, QString* target, QString* error) const;
  bool convert(const QString& path, const ConversionSettings& settings,
               QString* error);

 signals:
  void progressChanged(double percent);
  void logMessage(const QString& message);

 private:
  static void progressCallback(double percent, void* context);
  static void logCallback(const char* line, void* context);
};
