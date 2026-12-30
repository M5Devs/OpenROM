#include "core_bridge.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <cstring>

CoreBridge::CoreBridge(QObject* parent) : QObject(parent) {}

bool CoreBridge::detect(const QString& path, DetectedRom* result,
                        QString* error) const {
  const QByteArray nativePath = path.toUtf8();
  OpenRomFileInfo info{};
  if (!openrom_detect_file(nativePath.constData(), &info)) {
    if (error) {
      char* nativeError = openrom_last_error_copy();
      *error = QString::fromUtf8(nativeError ? nativeError : "Detection failed");
      openrom_free_string(nativeError);
    }
    return false;
  }
  if (result) {
    result->path = path;
    result->format = QString::fromUtf8(info.format);
    result->platform = QString::fromUtf8(info.platform);
    result->validTargets = QString::fromUtf8(info.valid_targets);
  }
  if (error) error->clear();
  return true;
}

QStringList CoreBridge::presets() const {
  char* json = openrom_presets_json();
  if (!json) return {};
  const QJsonDocument document = QJsonDocument::fromJson(json);
  openrom_free_string(json);
  QStringList ids;
  for (const QJsonValue& value : document.array()) {
    const QJsonObject preset = value.toObject();
    const QString id = preset.value("id").toString();
    const QString label = preset.value("label").toString();
    if (!id.isEmpty()) ids.append(label.isEmpty() ? id : label);
  }
  return ids;
}

bool CoreBridge::presetPlan(const QString& preset, const QString& platform,
                            const QString& format, QString* target,
                            QString* error) const {
  const QByteArray presetBytes = preset.toUtf8();
  const QByteArray platformBytes = platform.toUtf8();
  const QByteArray formatBytes = format.toUtf8();
  OpenRomPresetPlan plan{};
  const int ok = openrom_resolve_preset(presetBytes.constData(),
                                         platformBytes.constData(),
                                         formatBytes.constData(), 1, &plan);
  if (!ok) {
    if (error) *error = QString::fromUtf8(plan.explanation);
    return false;
  }
  if (target) *target = QString::fromUtf8(plan.target_format);
  if (error) error->clear();
  return true;
}

void CoreBridge::progressCallback(double percent, void* context) {
  CoreBridge* bridge = static_cast<CoreBridge*>(context);
  emit bridge->progressChanged(percent);
}

void CoreBridge::logCallback(const char* line, void* context) {
  CoreBridge* bridge = static_cast<CoreBridge*>(context);
  if (bridge && line) emit bridge->logMessage(QString::fromUtf8(line));
}

bool CoreBridge::convert(const QString& path,
                         const ConversionSettings& settings, QString* error) {
  const QByteArray input = path.toUtf8();
  const QByteArray output = settings.outputDirectory.toUtf8();
  const QByteArray target = settings.targetFormat.toUtf8();
  OpenRomConversionOptions options{};
  options.target_format = target.constData();
  options.verify_after = settings.verifyAfter ? 1 : 0;
  options.delete_source = settings.deleteSource ? 1 : 0;
  options.simd = settings.simd ? 1 : 0;
  OpenRomConversionResult result{};
  const bool ok = openrom_convert_with_log(
                      input.constData(), output.constData(), &options, &result,
                      progressCallback, logCallback, this) != 0;
  if (!ok) {
    if (error) *error = QString::fromUtf8(result.error);
    return false;
  }
  if (error) error->clear();
  return true;
}
