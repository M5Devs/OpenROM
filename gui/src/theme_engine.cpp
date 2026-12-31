#include "theme_engine.h"

#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QFontDatabase>
#include <QJsonDocument>
#include <QJsonValue>
#include <QPair>
#include <QRegularExpression>
#include <QTemporaryDir>
#include <QUrl>
#include <QVector>

#include "openrom.h"

#include <stdexcept>

namespace {
QColor mix(const QColor& first, const QColor& second, qreal amount) {
  const qreal keep = 1.0 - amount;
  return QColor::fromRgbF(first.redF() * keep + second.redF() * amount,
                          first.greenF() * keep + second.greenF() * amount,
                          first.blueF() * keep + second.blueF() * amount,
                          first.alphaF() * keep + second.alphaF() * amount);
}

QString rgba(const QColor& value, int alphaPercent) {
  return QStringLiteral("rgba(%1,%2,%3,%4%)")
      .arg(value.red())
      .arg(value.green())
      .arg(value.blue())
      .arg(alphaPercent);
}

QColor jsonColor(const QJsonObject& object, const QString& key,
                 const QColor& fallback) {
  const QString value = object.value(key).toString();
  if (value.isEmpty()) return fallback;
  const QColor parsed(value);
  return parsed.isValid() ? parsed : fallback;
}

QString esc(QString value) {
  value.replace('\\', QStringLiteral("\\\\"));
  value.replace('\'', QStringLiteral("\\'"));
  return value;
}
}  // namespace

ThemeEngine::ThemeEngine() {
  m_lastColors.background = QColor(QStringLiteral("#11131a"));
  m_lastColors.surface = QColor(QStringLiteral("#202430"));
  m_lastColors.sidebar = QColor(QStringLiteral("#191c26"));
  m_lastColors.card = QColor(QStringLiteral("#202430"));
  m_lastColors.border = QColor(QStringLiteral("#343947"));
  m_lastColors.accent = QColor(QStringLiteral("#7c5cff"));
  m_lastColors.accentSecondary = QColor(QStringLiteral("#967dff"));
  m_lastColors.text = QColor(QStringLiteral("#f0f2f8"));
  m_lastColors.textMuted = QColor(QStringLiteral("#a0a5b5"));
  m_lastColors.terminalBg = QColor(QStringLiteral("#0a0c11"));
  m_lastColors.terminalText = QColor(QStringLiteral("#a9f5bd"));
  m_lastColors.radius = 12;
  m_lastColors.font = QStringLiteral("Segoe UI");
}

ThemeEngine::~ThemeEngine() = default;

QString ThemeEngine::qssFromManifest(const QJsonObject& manifest,
                                     bool enableWallpaper,
                                     const QString& wallpaperPath) const {
  const QJsonObject colors = manifest.value("colors").toObject();
  const QJsonObject ui = manifest.value("ui").toObject();
  const QJsonObject legacy = manifest.value("openrom").toObject();

  const QColor background = jsonColor(colors, QStringLiteral("background"),
                                      QColor(QStringLiteral("#11131a")));
  const bool lightSurface = background.lightnessF() > 0.55;
  const QColor text = jsonColor(
      colors, QStringLiteral("text"),
      QColor(lightSurface ? QStringLiteral("#1b1f27") : QStringLiteral("#f0f2f8")));
  const QColor surface = jsonColor(
      colors, QStringLiteral("surface"),
      mix(background, lightSurface ? QColor(QStringLiteral("#000000"))
                                   : QColor(QStringLiteral("#ffffff")),
          0.08));
  const QColor card = jsonColor(colors, QStringLiteral("card"), surface);
  const QColor border = jsonColor(
      colors, QStringLiteral("border"),
      mix(surface, text, lightSurface ? 0.12 : 0.16));
  const QColor accent = jsonColor(colors, QStringLiteral("accent"),
                                  QColor(QStringLiteral("#7c5cff")));
  const QColor accentSecondary = jsonColor(
      colors, QStringLiteral("accentSecondary"), mix(accent, text, 0.18));
  const QColor textMuted = jsonColor(
      colors, QStringLiteral("textMuted"), mix(text, background, 0.48));
  const QColor sidebar = jsonColor(
      legacy, QStringLiteral("sidebarBg"), mix(background, card, 0.4));
  const QColor terminalBg = jsonColor(
      legacy, QStringLiteral("terminalBg"),
      mix(background, QColor(QStringLiteral("#000000")), 0.82));
  const QColor terminalText = jsonColor(
      legacy, QStringLiteral("terminalText"), QColor(QStringLiteral("#a9f5bd")));

  const qreal radius = qBound(0.0,
      ui.value(QStringLiteral("borderRadius"))
          .toDouble(manifest.value(QStringLiteral("borderRadius")).toDouble(12.0)),
      24.0);
  QString font = legacy.value(QStringLiteral("fontFamily"))
                     .toString(QStringLiteral("Segoe UI"));
  static const QRegularExpression validFont(
      QStringLiteral("^[\\p{L}\\p{N} _.-]{1,80}$"));
  if (!validFont.match(font).hasMatch()) font = QStringLiteral("Segoe UI");

  const QColor hover = mix(card, text, 0.07);
  const QColor pressed = mix(card, background, 0.32);
  const QColor borderStrong = mix(border, text, 0.2);
  const QColor disabled = mix(text, background, 0.58);
  const QColor inputBg = mix(card, background, 0.24);
  const QColor onAccent = accent.lightnessF() > 0.62
                              ? QColor(QStringLiteral("#101216"))
                              : QColor(QStringLiteral("#ffffff"));
  const QColor accentPressed = mix(accent, background, 0.2);
  const QString chevron = text.lightnessF() > 0.55
                              ? QStringLiteral("url(:/icons/chevron-dark.png)")
                              : QStringLiteral("url(:/icons/chevron-light.png)");

  m_lastColors.background = background;
  m_lastColors.surface = surface;
  m_lastColors.sidebar = sidebar;
  m_lastColors.card = card;
  m_lastColors.border = border;
  m_lastColors.accent = accent;
  m_lastColors.accentSecondary = accentSecondary;
  m_lastColors.text = text;
  m_lastColors.textMuted = textMuted;
  m_lastColors.terminalBg = terminalBg;
  m_lastColors.terminalText = terminalText;
  m_lastColors.radius = static_cast<int>(radius);
  m_lastColors.font = font;

  QString result = QString::fromUtf8(R"QSS(
QWidget {
  background-color: @bg@;
  color: @text@;
  font-family: "@font@";
  font-size: 10pt;
}
QMainWindow, QDialog { background-color: @bg@; }
QLabel { background: transparent; }
QFrame#sidebar {
  background-color: @sidebar@;
  border-right: 1px solid @border@;
}
QFrame#header {
  background-color: @bg@;
  border-bottom: 1px solid @border@;
}
QLabel#brandTitle {
  font-size: 18pt;
  font-weight: 700;
  color: @text@;
}
QLabel#brandSubtitle {
  color: @muted@;
  font-size: 8.5pt;
}
QLabel#pageTitle {
  font-size: 20pt;
  font-weight: 700;
}
QLabel#sectionTitle {
  font-size: 10pt;
  font-weight: 600;
}
QLabel#mutedLabel, QLabel#dropSubHint { color: @muted@; }
QFrame#card, QFrame#aboutHeroCard, QGroupBox {
  background-color: @card@;
  border: 1px solid @border@;
  border-radius: @radius@px;
}
QFrame#card QLabel, QFrame#aboutHeroCard QLabel { background: transparent; }
QLabel#aboutBuildLabel {
  color: @muted@;
  font-size: 9pt;
}
QLabel#aboutBadge {
  background-color: @accentSoft@;
  color: @accent@;
  border: 1px solid @accent@;
  border-radius: 8px;
  padding: 3px 9px;
  font-size: 8.5pt;
  font-weight: 600;
}
QLabel#aboutCredit {
  color: @text@;
  font-size: 9.5pt;
}
QFrame#pluginCard,
QFrame#romCard,
QFrame#patchQueueCard {
  background-color: @card@;
  border: 1px solid @border@;
  border-radius: @radius@px;
}
QFrame#pluginCard:hover {
  border-color: @accent@;
  background-color: @hover@;
}
QFrame#pluginEmptyCard {
  background-color: @card@;
  border: 1px solid @border@;
  border-radius: @radius@px;
}
QFrame#pluginEmptyCard QLabel { background: transparent; }
QLabel#pluginEmptyTitle { color: @muted@; font-size: 11pt; }
QFrame#pluginCard QLabel, QFrame#romCard QLabel,
QFrame#patchQueueCard QLabel { background: transparent; }
QLabel#pluginCardName {
  font-size: 11.5pt;
  font-weight: 700;
  color: @text@;
}
QLabel#pluginCardPublisher { color: @muted@; font-size: 9pt; }
QLabel#pluginCardDescription {
  color: @muted@;
  font-size: 9pt;
}
QLabel#pluginCardDownloads { color: @muted@; font-size: 8.5pt; }
QLabel#versionBadge, QLabel#verifiedBadge, QLabel#categoryChip,
QLabel#installedBadge, QLabel#pluginRoutePill, QLabel#formatPill,
QLabel#platformBadge {
  border-radius: 8px;
  padding: 2px 8px;
  font-size: 8.5pt;
  font-weight: 600;
}
QLabel#versionBadge {
  background-color: @accentSoft@;
  color: @accent@;
}
QLabel#verifiedBadge {
  background-color: rgba(46, 204, 113, 22%);
  color: #2ecc71;
}
QLabel#categoryChip, QLabel#installedBadge {
  background-color: @inputBg@;
  color: @muted@;
}
QLabel#pluginRoutePill {
  background-color: @accentSoft@;
  color: @accent@;
  font-weight: 500;
}
QLabel#platformBadge {
  background-color: @accentSoft@;
  color: @accent@;
  border: 1px solid @accent@;
  font-size: 9pt;
}
QLabel#formatPill {
  background-color: @inputBg@;
  color: @text@;
  border: 1px solid @border@;
}
QLabel#romCardName { font-size: 10.5pt; font-weight: 600; }
QLabel#romCardSize { color: @muted@; font-size: 9pt; }
QLabel#patchQueueName { font-size: 10pt; font-weight: 600; }
QToolButton#romRemoveButton, QToolButton#patchQueueRemoveButton {
  background: transparent;
  border: 1px solid transparent;
  border-radius: 9px;
  color: @muted@;
  font-size: 14pt;
}
QToolButton#romRemoveButton:hover, QToolButton#patchQueueRemoveButton:hover {
  background-color: @accentSoft@;
  border-color: @accent@;
  color: @accent@;
}
QPushButton[role="ghost"] {
  background: transparent;
  border: 1px solid @border@;
  color: @muted@;
  padding: 6px 12px;
}
QPushButton[role="ghost"]:hover {
  color: @text@;
  border-color: @borderStrong@;
  background-color: @hover@;
}
QGroupBox {
  margin-top: 12px;
  padding: 12px;
}
QGroupBox::title {
  subcontrol-origin: margin;
  subcontrol-position: top left;
  left: 12px;
  padding: 0 4px;
  color: @muted@;
}
QPushButton {
  background-color: @card@;
  color: @text@;
  border: 1px solid @border@;
  border-radius: @radius@px;
  padding: 7px 14px;
}
QPushButton:hover {
  background-color: @hover@;
  border-color: @borderStrong@;
}
QPushButton:pressed { background-color: @pressed@; }
QPushButton:disabled {
  color: @disabled@;
  background-color: @card@;
  border-color: @border@;
}
QPushButton#navButton {
  background: transparent;
  border: 0;
  border-radius: 10px;
  padding: 0;
}
QPushButton#navButton:hover { background-color: @navHover@; }
QPushButton#navButton:checked {
  background-color: @accentSoft@;
  border-left: 3px solid @accent@;
  border-top-left-radius: 0;
  border-bottom-left-radius: 0;
}
QPushButton#primaryButton,
QPushButton[role="primary"] {
  background-color: @accent@;
  color: @onAccent@;
  border: 0;
  font-weight: 700;
  padding: 9px 20px;
}
QPushButton#primaryButton:hover,
QPushButton[role="primary"]:hover { background-color: @accentSecondary@; }
QPushButton#primaryButton:pressed,
QPushButton[role="primary"]:pressed { background-color: @accentPressed@; }
QPushButton#primaryButton:disabled,
QPushButton[role="primary"]:disabled {
  background-color: @border@;
  color: @disabled@;
}
QPushButton#pluginInstallButton {
  background-color: @accent@;
  color: @onAccent@;
  border: 0;
  font-weight: 700;
  padding: 7px 16px;
}
QPushButton#pluginInstallButton:hover { background-color: @accentSecondary@; }
QPushButton#pluginInstallButton:pressed { background-color: @accentPressed@; }
QPushButton#pluginInstallButton:disabled {
  background-color: @border@;
  color: @disabled@;
}
QPushButton#pluginDetailsButton {
  background: transparent;
  border: 1px solid @border@;
  color: @muted@;
  padding: 6px 12px;
}
QPushButton#pluginDetailsButton:hover {
  color: @text@;
  border-color: @borderStrong@;
  background-color: @hover@;
}
QPushButton#secondaryButton,
QPushButton[role="secondary"] {
  background: transparent;
  border: 1px solid @accent@;
  color: @accent@;
}
QPushButton#secondaryButton:hover,
QPushButton[role="secondary"]:hover { background-color: @accentSoft@; }
QPushButton[role="pill"] {
  background: transparent;
  border: 1px solid @border@;
  border-radius: 14px;
  color: @muted@;
  padding: 5px 13px;
}
QPushButton[role="pill"]:hover {
  color: @text@;
  border-color: @borderStrong@;
  background-color: @hover@;
}
QPushButton[role="pill"]:checked {
  background-color: @accentSoft@;
  border-color: @accent@;
  color: @accent@;
}
QPushButton#ghostButton {
  background: transparent;
  border: 1px solid transparent;
  color: @muted@;
  padding: 6px 10px;
}
QPushButton#ghostButton:hover {
  color: @text@;
  background-color: @hover@;
  border-color: @border@;
}
QPushButton#dropZone {
  background-color: @card@;
  border: 1px dashed @borderStrong@;
  border-radius: @radius@px;
  padding: 20px;
  text-align: center;
}
QPushButton#dropZone:hover {
  border-color: @accent@;
  background-color: @hover@;
}
QLineEdit, QComboBox, QListWidget, QPlainTextEdit {
  background-color: @inputBg@;
  border: 1px solid @border@;
  border-radius: @radius@px;
  padding: 6px 8px;
  selection-background-color: @accent@;
  selection-color: @onAccent@;
}
QLineEdit:focus, QComboBox:focus, QListWidget:focus, QPlainTextEdit:focus {
  border-color: @accent@;
}
QComboBox { padding-right: 24px; }
QComboBox::drop-down {
  subcontrol-origin: padding;
  subcontrol-position: top right;
  width: 22px;
  border: 0;
  background: transparent;
}
QComboBox::down-arrow {
  image: @chevron@;
  width: 10px;
  height: 6px;
}
QComboBox QAbstractItemView {
  background-color: @card@;
  border: 1px solid @border@;
  border-radius: 6px;
  padding: 4px;
  selection-background-color: @accentSoft@;
  selection-color: @text@;
  outline: 0;
}
QCheckBox { background: transparent; spacing: 8px; }
QCheckBox::indicator {
  width: 16px;
  height: 16px;
  border: 1px solid @borderStrong@;
  border-radius: 4px;
  background-color: @inputBg@;
}
QCheckBox::indicator:hover { border-color: @accent@; }
QCheckBox::indicator:checked {
  background-color: @accent@;
  border-color: @accent@;
  image: url(:/icons/check-white.png);
}
QListWidget#romList {
  background: transparent;
  border: 0;
  padding: 0;
}
QListWidget#romList::item {
  background: transparent;
  border: 0;
  padding: 0;
}
QTabWidget::pane {
  background: transparent;
  border: 1px solid @border@;
  border-radius: @radius@px;
  top: -1px;
}
QTabBar::tab {
  background: transparent;
  color: @muted@;
  padding: 8px 16px;
  border-bottom: 2px solid transparent;
  margin-right: 2px;
}
QTabBar::tab:hover { color: @text@; }
QTabBar::tab:selected {
  color: @text@;
  border-bottom-color: @accent@;
}
QScrollArea#pluginStoreScroll,
QScrollArea#pluginCategoryScroll {
  background: transparent;
  border: 0;
}
QScrollArea#pluginStoreScroll > QWidget > QWidget,
QScrollArea#pluginCategoryScroll > QWidget > QWidget {
  background: transparent;
}
QTextBrowser#pluginReadmeView {
  background-color: @inputBg@;
  border: 1px solid @border@;
  border-radius: @radius@px;
  padding: 12px;
}
QProgressBar {
  background-color: @inputBg@;
  border: 0;
  border-radius: 4px;
  min-height: 8px;
  max-height: 8px;
  color: transparent;
}
QProgressBar::chunk { background-color: @accent@; border-radius: 4px; }
QPlainTextEdit#conversionLog {
  background-color: @terminalBg@;
  color: @terminalText@;
  border: 1px solid @border@;
  font-family: monospace;
}
QScrollBar:vertical {
  background: transparent;
  width: 10px;
  margin: 2px;
}
QScrollBar::handle:vertical {
  background-color: @borderStrong@;
  border-radius: 4px;
  min-height: 24px;
}
QScrollBar::handle:vertical:hover { background-color: @muted@; }
QToolTip {
  background-color: @card@;
  color: @text@;
  border: 1px solid @border@;
  padding: 5px 8px;
  border-radius: 6px;
}
QStatusBar {
  background-color: @sidebar@;
  color: @muted@;
  border-top: 1px solid @border@;
}
QMenuBar, QMenu { background-color: @card@; color: @text@; }
QMenu::item:selected { background-color: @accentSoft@; }
)QSS");

  const QVector<QPair<QString, QString>> replacements = {
      {QStringLiteral("@bg@"), background.name()},
      {QStringLiteral("@text@"), text.name()},
      {QStringLiteral("@font@"), esc(font)},
      {QStringLiteral("@sidebar@"), sidebar.name()},
      {QStringLiteral("@border@"), border.name()},
      {QStringLiteral("@muted@"), textMuted.name()},
      {QStringLiteral("@card@"), card.name()},
      {QStringLiteral("@radius@"), QString::number(radius, 'f', 0)},
      {QStringLiteral("@hover@"), hover.name()},
      {QStringLiteral("@pressed@"), pressed.name()},
      {QStringLiteral("@borderStrong@"), borderStrong.name()},
      {QStringLiteral("@disabled@"), disabled.name()},
      {QStringLiteral("@accent@"), accent.name()},
      {QStringLiteral("@accentSecondary@"), accentSecondary.name()},
      {QStringLiteral("@accentPressed@"), accentPressed.name()},
      {QStringLiteral("@accentSoft@"), rgba(accent, 16)},
      {QStringLiteral("@navHover@"), rgba(text, 7)},
      {QStringLiteral("@onAccent@"), onAccent.name()},
      {QStringLiteral("@inputBg@"), inputBg.name()},
      {QStringLiteral("@terminalBg@"), terminalBg.name()},
      {QStringLiteral("@terminalText@"), terminalText.name()},
      {QStringLiteral("@chevron@"), chevron}};
  for (const auto& replacement : replacements)
    result.replace(replacement.first, replacement.second);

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
              {"text", "#f8eaff"}, {"textMuted", "#b69ac9"},
              {"border", "#59305b"}};
    extra = {{"sidebarBg", "#170f20"}, {"terminalBg", "#090711"},
             {"terminalText", "#00e5ff"}, {"fontFamily", "Consolas"}};
  } else if (preset.compare("terminal", Qt::CaseInsensitive) == 0) {
    colors = {{"background", "#080b08"}, {"surface", "#111711"},
              {"accent", "#41d66f"}, {"accentSecondary", "#7df29b"},
              {"text", "#d4f5d8"}, {"textMuted", "#90a993"},
              {"border", "#263a29"}};
    extra = {{"sidebarBg", "#0b100c"}, {"terminalBg", "#050705"},
             {"terminalText", "#68f08c"}, {"fontFamily", "Consolas"}};
  } else if (preset.compare("minimal", Qt::CaseInsensitive) == 0) {
    colors = {{"background", "#f4f6fb"}, {"surface", "#ffffff"},
              {"accent", "#3b6cf6"}, {"accentSecondary", "#5b86ff"},
              {"text", "#1b1f27"}, {"textMuted", "#687085"},
              {"border", "#d9deea"}};
    extra = {{"sidebarBg", "#eef1f8"}, {"terminalBg", "#101216"},
             {"terminalText", "#b7d2ff"}, {"fontFamily", "Arial"}};
    radius = QStringLiteral("8");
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
