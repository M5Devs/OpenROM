#include "theme_engine.h"

#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QFontDatabase>
#include <QJsonDocument>
#include <QJsonValue>
#include <QUrl>
#include <QRegularExpression>
#include <QTemporaryDir>

#include "openrom.h"

#include <stdexcept>

namespace {
QString color(const QJsonObject& colors, const QString& key,
              const QString& fallback) {
  const QString value = colors.value(key).toString();
  static const QRegularExpression valid(QStringLiteral("^#[0-9A-Fa-f]{6}([0-9A-Fa-f]{2})?$"));
  return valid.match(value).hasMatch() ? value : fallback;
}

QString esc(QString value) {
  value.replace('\\', QStringLiteral("\\\\"));
  value.replace('\'', QStringLiteral("\\'"));
  return value;
}
}

ThemeEngine::ThemeEngine() = default;
ThemeEngine::~ThemeEngine() = default;

QString ThemeEngine::qssFromManifest(const QJsonObject& manifest,
                                     bool enableWallpaper,
                                     const QString& wallpaperPath) const {
  const QJsonObject colors = manifest.value("colors").toObject();
  const QJsonObject ui = manifest.value("ui").toObject();
  const QJsonObject legacy = manifest.value("openrom").toObject();
  const qreal radius = qBound(0.0,
      ui.value("borderRadius").toDouble(manifest.value("borderRadius").toDouble(12.0)),
      24.0);
  QString font = legacy.value("fontFamily").toString(QStringLiteral("Segoe UI"));
  static const QRegularExpression validFont(
      QStringLiteral("^[\\p{L}\\p{N} _.-]{1,80}$"));
  if (!validFont.match(font).hasMatch()) font = QStringLiteral("Segoe UI");
  QString result = QStringLiteral(
      "QWidget { background-color: %1; color: %2; font-family: \"%3\"; }"
      "QMainWindow, QDialog { background-color: %1; }"
      "QFrame#sidebar { background-color: %4; }"
      "QFrame#card, QGroupBox { background-color: %5; border: 1px solid %6;"
      " border-radius: %7px; }"
      "QPushButton { background-color: %8; color: %2; border: 0;"
      " border-radius: %7px; padding: 8px 14px; }"
      "QPushButton:hover { background-color: %9; }"
      "QLineEdit, QComboBox, QListWidget { background-color: %5;"
      " border: 1px solid %6; border-radius: %7px; padding: 6px; }"
      "QProgressBar { background-color: %5; border: 0; border-radius: 4px; }"
      "QProgressBar::chunk { background-color: %8; border-radius: 4px; }"
      "QPlainTextEdit { background-color: %10; color: %11; border: 0;"
      " font-family: monospace; }"
      "QLabel#pluginTrustWarning { color: #ffd166; background-color: #3a2b12;"
      " border: 1px solid #8a641c; border-radius: 6px; padding: 8px; }");
  const QString values[] = {
      color(colors, "background", "#11131a"),
      color(colors, "text", "#f0f2f8"), font,
      color(legacy, "sidebarBg", "#191c26"),
      color(colors, "card", color(colors, "surface", "#202430")),
      color(colors, "border", "#343947"),
      QString::number(radius), color(colors, "accent", "#7c5cff"),
      color(colors, "accentSecondary", "#967dff"),
      color(legacy, "terminalBg", "#0a0c11"),
      color(legacy, "terminalText", "#a9f5bd")};
  for (const QString& value : values) result = result.arg(value);
  if (enableWallpaper && !wallpaperPath.isEmpty() &&
      QFileInfo(wallpaperPath).isFile() &&
      QFileInfo(wallpaperPath).suffix().compare("gif", Qt::CaseInsensitive) != 0) {
    result += QStringLiteral("QFrame#content { background-image: url('%1');"
                             " background-position: center; }")
                  .arg(esc(QUrl::fromLocalFile(wallpaperPath).toString()));
  }
  return result;
}

QString ThemeEngine::builtInQss(const QString& preset) const {
  QJsonObject colors;
  QJsonObject extra;
  QString radius = QStringLiteral("12");
  if (preset.compare("cyberpunk", Qt::CaseInsensitive) == 0) {
    colors = {{"background", "#100b18"}, {"surface", "#20142c"},
              {"accent", "#ff2ea6"}, {"accentSecondary", "#00e5ff"},
              {"text", "#f8eaff"}, {"border", "#59305b"}};
    extra = {{"sidebarBg", "#170f20"}, {"terminalBg", "#090711"},
             {"terminalText", "#00e5ff"}, {"fontFamily", "Consolas"}};
  } else if (preset.compare("terminal", Qt::CaseInsensitive) == 0) {
    colors = {{"background", "#080b08"}, {"surface", "#111711"},
              {"accent", "#41d66f"}, {"text", "#d4f5d8"},
              {"textMuted", "#90a993"}, {"border", "#263a29"}};
    extra = {{"sidebarBg", "#0b100c"}, {"terminalBg", "#050705"},
             {"terminalText", "#68f08c"}, {"fontFamily", "Consolas"}};
  } else if (preset.compare("minimal", Qt::CaseInsensitive) == 0) {
    colors = {{"background", "#17191d"}, {"surface", "#22252a"},
              {"accent", "#78a9ff"}, {"text", "#f0f1f3"},
              {"textMuted", "#a4a8b0"}, {"border", "#30343b"}};
    extra = {{"sidebarBg", "#1c1f24"}, {"terminalBg", "#101216"},
             {"terminalText", "#b7d2ff"}, {"fontFamily", "Arial"}};
    radius = QStringLiteral("6");
  } else {
    colors = {{"background", "#11131a"}, {"surface", "#202430"},
              {"accent", "#7c5cff"}, {"accentSecondary", "#967dff"},
              {"text", "#f0f2f8"}, {"textMuted", "#a0a5b5"},
              {"border", "#343947"}};
    extra = {{"sidebarBg", "#191c26"}, {"terminalBg", "#0a0c11"},
             {"terminalText", "#a9f5bd"}, {"fontFamily", "Segoe UI"}};
  }
  QJsonObject manifest{{"colors", colors}, {"openrom", extra},
                       {"borderRadius", radius.toDouble()}};
  return qssFromManifest(manifest);
}

QString ThemeEngine::loadSkin(const QString& skinPath, bool enableWallpaper) {
  QString root = skinPath;
  if (QFileInfo(skinPath).suffix().compare("orskin", Qt::CaseInsensitive) == 0) {
    m_skinDirectory.reset(new QTemporaryDir);
    if (!m_skinDirectory->isValid())
      throw std::runtime_error("Could not create temporary skin directory");
    const QByteArray archive = skinPath.toUtf8();
    const QByteArray output = m_skinDirectory->path().toUtf8();
    OpenRomCompressionResult extracted{};
    if (!openrom_extract_archive(archive.constData(), output.constData(), 0,
                                 &extracted, nullptr, nullptr))
      throw std::runtime_error(extracted.error[0] ? extracted.error
                                                   : "Could not extract .orskin");
    root = m_skinDirectory->path();
  }

  QString manifestPath = root;
  if (QFileInfo(root).isDir()) {
    QDirIterator iterator(root, {"skin.json"}, QDir::Files,
                          QDirIterator::Subdirectories);
    if (!iterator.hasNext()) throw std::runtime_error("skin.json not found");
    manifestPath = iterator.next();
  }
  QFile file(manifestPath);
  if (!file.open(QIODevice::ReadOnly))
    throw std::runtime_error(file.errorString().toStdString());
  QJsonParseError parseError{};
  const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
  if (parseError.error != QJsonParseError::NoError || !document.isObject())
    throw std::runtime_error("Invalid skin.json");
  QJsonObject manifest = document.object();
  const int specVersion = manifest.value("specVersion").toInt(2);
  if (specVersion > 2) throw std::runtime_error("Unsupported .orskin version");
  const QString fontFile = manifest.value("fontFileName").toString();
  if (!fontFile.isEmpty() && QFileInfo(fontFile).fileName() == fontFile) {
    const QString fontPath =
        QFileInfo(manifestPath).absoluteDir().filePath(fontFile);
    if (QFileInfo(fontPath).isFile()) {
      const int fontId = QFontDatabase::addApplicationFont(fontPath);
      if (fontId >= 0) {
        const QStringList families =
            QFontDatabase::applicationFontFamilies(fontId);
        if (!families.isEmpty()) {
          QJsonObject extra = manifest.value("openrom").toObject();
          extra.insert("fontFamily", families.first());
          manifest.insert("openrom", extra);
        }
      }
    }
  }
  QString wallpaper;
  QDirIterator wallpapers(QFileInfo(manifestPath).absolutePath(),
                          {"wallpaper.png", "wallpaper.jpg", "wallpaper.jpeg"},
                          QDir::Files, QDirIterator::Subdirectories);
  if (wallpapers.hasNext()) wallpaper = wallpapers.next();
  return qssFromManifest(manifest, enableWallpaper, wallpaper);
}
