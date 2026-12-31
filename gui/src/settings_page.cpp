#include "settings_page.h"

#include "theme_engine.h"
#include "openrom.h"

#include <QCheckBox>
#include <QApplication>
#include <QComboBox>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSettings>
#include <QSignalBlocker>
#include <QScrollArea>
#include <QTemporaryDir>
#include <QToolButton>
#include <QVBoxLayout>

namespace {
QString text(const char* source) {
  return QCoreApplication::translate("OpenROM", source);
}
}

SettingsPage::SettingsPage(ThemeEngine* themeEngine, QString initialLocale,
                           QString initialSkin, QWidget* parent)
    : QWidget(parent),
      m_themeEngine(themeEngine),
      m_initialSkin(std::move(initialSkin)) {
  auto* outer = new QVBoxLayout(this);
  auto* scroll = new QScrollArea(this);
  scroll->setWidgetResizable(true);
  scroll->setFrameShape(QFrame::NoFrame);
  auto* holder = new QWidget(scroll);
  auto* holderLayout = new QHBoxLayout(holder);
  holderLayout->setContentsMargins(24, 20, 24, 20);
  holderLayout->setSpacing(0);
  auto* content = new QWidget(holder);
  content->setObjectName(QStringLiteral("settingsContent"));
  content->setMinimumWidth(640);
  content->setMaximumWidth(1040);
  auto* root = new QVBoxLayout(content);
  root->setContentsMargins(0, 0, 0, 0);
  holderLayout->addWidget(content, 1, Qt::AlignHCenter);
  QSettings settings;
  auto* appearance = new QGroupBox(text("Settings"), this);
  appearance->setObjectName(QStringLiteral("settingsAppearanceGroup"));
  m_appearanceForm = new QFormLayout(appearance);
  m_locale = new QComboBox(appearance);
  m_locale->setObjectName(QStringLiteral("settingsLocaleSelector"));
  const QList<QPair<QString, QString>> locales = {
      {QStringLiteral("English"), QStringLiteral("en")},
      {QStringLiteral("العربية"), QStringLiteral("ar")},
      {QStringLiteral("Deutsch"), QStringLiteral("de")},
      {QStringLiteral("Español"), QStringLiteral("es")},
      {QStringLiteral("Français"), QStringLiteral("fr")},
      {QStringLiteral("Italiano"), QStringLiteral("it")},
      {QStringLiteral("日本語"), QStringLiteral("ja")},
      {QStringLiteral("Português"), QStringLiteral("pt")},
      {QStringLiteral("Русский"), QStringLiteral("ru")},
      {QStringLiteral("Türkçe"), QStringLiteral("tr")},
      {QStringLiteral("简体中文"), QStringLiteral("zh")},
      {QStringLiteral("繁體中文"), QStringLiteral("zh_TW")}};
  for (const auto& locale : locales) m_locale->addItem(locale.first, locale.second);
  m_locale->setCurrentIndex(qMax(0, m_locale->findData(initialLocale)));
  m_theme = new QComboBox(appearance);
  m_theme->setObjectName(QStringLiteral("settingsThemeSelector"));
  m_theme->addItems({QStringLiteral("Gaming"), QStringLiteral("Cyberpunk"),
                     QStringLiteral("Terminal"), QStringLiteral("Minimal")});
  for (int i = 0; i < m_theme->count(); ++i)
    m_theme->setItemData(i, m_theme->itemText(i));
  if (!m_initialSkin.isEmpty()) {
    m_theme->addItem(QStringLiteral("Imported: %1")
                         .arg(QFileInfo(m_initialSkin).fileName()),
                     QStringLiteral("skin:") + m_initialSkin);
    m_theme->setCurrentIndex(m_theme->count() - 1);
  } else {
    m_theme->setCurrentIndex(qMax(0, m_theme->findText(
        settings.value(QStringLiteral("ui/theme"), QStringLiteral("Gaming")).toString())));
  }
  m_appearanceForm->addRow(text("Language"), m_locale);
  m_appearanceForm->addRow(text("Theme"), m_theme);
  auto* importSkin = new QPushButton(text("Import .orskin"), appearance);
  importSkin->setObjectName(QStringLiteral("settingsImportSkin"));
  m_appearanceForm->addRow(importSkin);
  root->addWidget(appearance);

  auto* defaults = new QGroupBox(text("Conversion Settings"), this);
  defaults->setObjectName(QStringLiteral("settingsDefaultsGroup"));
  auto* defaultsLayout = new QVBoxLayout(defaults);
  m_simd = new QCheckBox(text("SIMD mode"), defaults);
  m_simd->setObjectName(QStringLiteral("settingsSimdDefault"));
  m_verify = new QCheckBox(text("Verify after conversion"), defaults);
  m_verify->setObjectName(QStringLiteral("settingsVerifyDefault"));
  m_deleteSource = new QCheckBox(text("Delete source after conversion"), defaults);
  m_deleteSource->setObjectName(QStringLiteral("settingsDeleteDefault"));
  m_simd->setChecked(settings.value(QStringLiteral("conversion/simd"), false).toBool());
  m_verify->setChecked(settings.value(QStringLiteral("conversion/verifyAfter"), false).toBool());
  m_deleteSource->setChecked(settings.value(QStringLiteral("conversion/deleteSource"), false).toBool());
  auto* simdRow = new QHBoxLayout;
  auto* simdInfo = new QToolButton(defaults);
  simdInfo->setText(QStringLiteral("(i)"));
  simdInfo->setObjectName(QStringLiteral("settingsSimdInfo"));
  simdInfo->setToolTip(QStringLiteral("Information about SIMD mode"));
  simdRow->addWidget(m_simd);
  simdRow->addWidget(simdInfo);
  simdRow->addStretch(1);
  defaultsLayout->addLayout(simdRow);
  defaultsLayout->addWidget(m_verify);
  defaultsLayout->addWidget(m_deleteSource);
  root->addWidget(defaults);

  auto* online = new QGroupBox(text("Online Features"), this);
  online->setObjectName(QStringLiteral("settingsOnlineGroup"));
  auto* onlineLayout = new QVBoxLayout(online);
  auto* privacy = new QLabel(
      text("All features are opt-in. No data is collected without your consent."),
      online);
  privacy->setObjectName(QStringLiteral("settingsOnlinePrivacy"));
  privacy->setWordWrap(true);
  onlineLayout->addWidget(privacy);
  m_retroAchievements = new QCheckBox(
      text("Enable RetroAchievements hash check"), online);
  m_retroAchievements->setObjectName(QStringLiteral("settingsRetroAchievements"));
  m_retroAchievements->setChecked(
      settings.value(QStringLiteral("online/retroAchievementsEnabled"), false).toBool());
  auto* raForm = new QFormLayout;
  m_raUsername = new QLineEdit(
      settings.value(QStringLiteral("online/retroAchievementsUsername")).toString(), online);
  m_raUsername->setObjectName(QStringLiteral("settingsRaUsername"));
  m_raApiKey = new QLineEdit(online);
  m_raApiKey->setObjectName(QStringLiteral("settingsRaApiKey"));
  m_raApiKey->setEchoMode(QLineEdit::Password);
  m_raApiKey->setToolTip(QStringLiteral("Kept in memory only; it is not saved in settings."));
  raForm->addRow(text("Username"), m_raUsername);
  raForm->addRow(text("API Key"), m_raApiKey);
  onlineLayout->addWidget(m_retroAchievements);
  onlineLayout->addLayout(raForm);
  m_hasheous = new QCheckBox(text("Enable Hasheous hash lookup"), online);
  m_hasheous->setObjectName(QStringLiteral("settingsHasheous"));
  m_hasheous->setToolTip(text("Identifies games by transmitting the ROM SHA-1 to hasheous.org. Off by default; only your file hash is sent."));
  m_hasheous->setChecked(settings.value(QStringLiteral("online/hasheousEnabled"), false).toBool());
  onlineLayout->addWidget(m_hasheous);
  root->addWidget(online);

  auto* privacyGroup = new QGroupBox(text("Privacy"), this);
  privacyGroup->setObjectName(QStringLiteral("settingsPrivacyGroup"));
  auto* privacyLayout = new QVBoxLayout(privacyGroup);
  m_crashReporting = new QCheckBox(
      text("Send anonymous crash reports (Sentry)"), privacyGroup);
  m_crashReporting->setObjectName(QStringLiteral("settingsCrashReporting"));
  m_crashReporting->setChecked(openrom_crash_reporting_enabled() != 0);
  m_crashDescription = new QLabel(
      text("Off by default. Only the OpenROM version, operating system, "
           "architecture, and anonymized stack traces are sent. File paths, "
           "ROM names, usernames, and command-line arguments are removed."),
      privacyGroup);
  m_crashDescription->setObjectName(
      QStringLiteral("settingsCrashReportingDescription"));
  m_crashDescription->setWordWrap(true);
  privacyLayout->addWidget(m_crashReporting);
  privacyLayout->addWidget(m_crashDescription);
  root->addWidget(privacyGroup);

  auto* editor = new QGroupBox(text("Theme Editor"), this);
  editor->setObjectName(QStringLiteral("settingsThemeEditorGroup"));
  auto* editorLayout = new QVBoxLayout(editor);
  m_editorForm = new QFormLayout;
  m_skinName = new QLineEdit(QStringLiteral("Custom OpenROM Theme"), editor);
  m_background = new QLineEdit(QStringLiteral("#11131a"), editor);
  m_surface = new QLineEdit(QStringLiteral("#202430"), editor);
  m_accent = new QLineEdit(QStringLiteral("#7c5cff"), editor);
  m_text = new QLineEdit(QStringLiteral("#f0f2f8"), editor);
  m_font = new QLineEdit(QStringLiteral("Segoe UI"), editor);
  m_skinName->setObjectName(QStringLiteral("themeEditorName"));
  m_background->setObjectName(QStringLiteral("themeEditorBackground"));
  m_surface->setObjectName(QStringLiteral("themeEditorSurface"));
  m_accent->setObjectName(QStringLiteral("themeEditorAccent"));
  m_text->setObjectName(QStringLiteral("themeEditorText"));
  m_font->setObjectName(QStringLiteral("themeEditorFont"));
  m_editorForm->addRow(text("Theme Name"), m_skinName);
  m_editorForm->addRow(text("Background"), m_background);
  m_editorForm->addRow(text("Surface"), m_surface);
  m_editorForm->addRow(text("Accent"), m_accent);
  m_editorForm->addRow(text("Text Primary"), m_text);
  m_editorForm->addRow(text("Choose Font"), m_font);
  editorLayout->addLayout(m_editorForm);
  auto* editorActions = new QHBoxLayout;
  auto* preview = new QPushButton(text("Live Preview"), editor);
  preview->setObjectName(QStringLiteral("themeEditorPreview"));
  auto* exportSkin = new QPushButton(text("Export .orskin"), editor);
  exportSkin->setObjectName(QStringLiteral("themeEditorExport"));
  editorActions->addWidget(preview);
  editorActions->addStretch(1);
  editorActions->addWidget(exportSkin);
  editorLayout->addLayout(editorActions);
  root->addWidget(editor);
  root->addStretch(1);
  scroll->setWidget(holder);
  outer->addWidget(scroll);

  connect(m_locale, QOverload<int>::of(&QComboBox::currentIndexChanged),
          this, [this](int index) {
    if (index < 0) return;
    const QString locale = m_locale->itemData(index).toString();
    QSettings().setValue(QStringLiteral("ui/locale"), locale);
    emit localeChanged(locale);
  });
  connect(m_theme, QOverload<int>::of(&QComboBox::currentIndexChanged),
          this, [this](int index) {
    if (index < 0) return;
    const QString data = m_theme->itemData(index).toString();
    if (data.startsWith(QStringLiteral("skin:"))) {
      const QString path = data.mid(5);
      QSettings().setValue(QStringLiteral("ui/skinPath"), path);
      emit skinImported(path);
    } else {
      QSettings().setValue(QStringLiteral("ui/theme"), data);
      QSettings().remove(QStringLiteral("ui/skinPath"));
      emit themeChanged(data);
    }
  });
  connect(importSkin, &QPushButton::clicked, this, [this] {
    const QString path = QFileDialog::getOpenFileName(this, text("Import .orskin"),
        QString(), QStringLiteral("OpenROM skin (*.orskin)"));
    if (path.isEmpty()) return;
    m_initialSkin = path;
    QSettings().setValue(QStringLiteral("ui/skinPath"), path);
    const QString skinData = QStringLiteral("skin:") + path;
    int index = m_theme->findData(skinData);
    if (index < 0) {
      m_theme->addItem(QStringLiteral("Imported: %1")
                           .arg(QFileInfo(path).fileName()),
                       skinData);
      index = m_theme->count() - 1;
    }
    const QSignalBlocker blocker(m_theme);
    m_theme->setCurrentIndex(index);
    emit skinImported(path);
  });
  const auto defaultsChanged = [this] {
    QSettings settings;
    settings.setValue(QStringLiteral("conversion/simd"), m_simd->isChecked());
    settings.setValue(QStringLiteral("conversion/verifyAfter"), m_verify->isChecked());
    settings.setValue(QStringLiteral("conversion/deleteSource"), m_deleteSource->isChecked());
    emit defaultTogglesChanged(m_simd->isChecked(), m_verify->isChecked(),
                              m_deleteSource->isChecked());
  };
  connect(m_simd, &QCheckBox::toggled, this, defaultsChanged);
  connect(simdInfo, &QToolButton::clicked, this, [this] {
    QMessageBox::information(this, text("SIMD mode"),
        QStringLiteral("SIMD uses supported CPU instructions to speed up conversion. "
                       "If unavailable, OpenROM safely uses its standard path."));
  });
  connect(m_verify, &QCheckBox::toggled, this, defaultsChanged);
  connect(m_deleteSource, &QCheckBox::clicked, this, [this](bool checked) {
    if (checked && QMessageBox::warning(this, text("Delete source files?"),
        text("Original ROM files will be permanently deleted after a "
             "successful conversion. Continue?"),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) {
      m_deleteSource->setChecked(false);
    }
  });
  connect(m_deleteSource, &QCheckBox::toggled, this, defaultsChanged);
  const auto onlineConfirm = [this](QCheckBox* checkbox, const QString& service) {
    if (checkbox->isChecked() &&
        QMessageBox::question(this, QStringLiteral("Enable online lookup"),
            QStringLiteral("%1 will receive a ROM hash only when you use hash lookup. Enable it?")
                .arg(service),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
      checkbox->setChecked(false);
    persistOnlinePreferences();
  };
  connect(m_retroAchievements, &QCheckBox::clicked, this,
          [onlineConfirm, this](bool) {
            onlineConfirm(m_retroAchievements, QStringLiteral("RetroAchievements"));
          });
  connect(m_hasheous, &QCheckBox::clicked, this,
          [onlineConfirm, this](bool) {
            onlineConfirm(m_hasheous, QStringLiteral("Hasheous"));
          });
  connect(m_raUsername, &QLineEdit::textChanged,
          this, [this] { persistOnlinePreferences(); });
  connect(m_raApiKey, &QLineEdit::textChanged,
          this, [this] { persistOnlinePreferences(); });
  connect(m_crashReporting, &QCheckBox::toggled, this, [this](bool checked) {
    openrom_set_crash_reporting_enabled(checked ? 1 : 0);
    openrom_set_crash_reporting_asked(1);
    if (checked)
      openrom_init_crash_reporting();
    else
      openrom_shutdown_crash_reporting();
    emit crashReportingChanged(checked);
  });
  connect(preview, &QPushButton::clicked, this, [this] {
    qApp->setStyleSheet(m_themeEngine->qssFromManifest(themeManifest()));
  });
  connect(exportSkin, &QPushButton::clicked, this, [this] {
    const QString output = QFileDialog::getSaveFileName(this,
        text("Export .orskin"), m_skinName->text().trimmed() + QStringLiteral(".orskin"),
        QStringLiteral("OpenROM skin (*.orskin)"));
    if (output.isEmpty()) return;
    QString error;
    if (!exportSkinBundle(output, &error)) {
      QMessageBox::warning(this, text("Theme Editor"),
          QStringLiteral("Export failed: %1").arg(error));
      return;
    }
    QMessageBox::information(this, text("Theme Editor"),
        QStringLiteral("Exported %1").arg(output));
  });
}

bool SettingsPage::exportSkinBundle(const QString& output, QString* error) const {
    QTemporaryDir directory;
    if (!directory.isValid()) {
      if (error) *error = QStringLiteral("Could not create temporary skin directory.");
      return false;
    }
    QFile manifest(QDir(directory.path()).filePath(QStringLiteral("skin.json")));
    if (!manifest.open(QIODevice::WriteOnly) ||
        manifest.write(QJsonDocument(themeManifest()).toJson(QJsonDocument::Indented)) < 0) {
      if (error) *error = QStringLiteral("Could not write skin.json.");
      return false;
    }
    manifest.close();
    OpenRomCompressionResult result{};
    const QString archiveDir = directory.path();
    const int ok = openrom_compress(
        manifest.fileName().toUtf8().constData(), archiveDir.toUtf8().constData(),
        "zip", "normal", 0, &result, nullptr, nullptr);
    const QString generated = QDir(archiveDir).filePath(QStringLiteral("skin.zip"));
    const QString finalPath = output.endsWith(QStringLiteral(".orskin"),
        Qt::CaseInsensitive) ? output : output + QStringLiteral(".orskin");
    if (!ok || !result.success || !QFile::rename(generated, finalPath)) {
      if (error) *error = QString::fromUtf8(result.error);
      if (error && error->isEmpty()) *error = QStringLiteral("Could not write .orskin archive.");
      return false;
    }
    if (error) error->clear();
    return true;
}

void SettingsPage::retranslateUi() {
  findChild<QGroupBox*>(QStringLiteral("settingsAppearanceGroup"))
      ->setTitle(text("Settings"));
  findChild<QGroupBox*>(QStringLiteral("settingsDefaultsGroup"))
      ->setTitle(text("Conversion Settings"));
  findChild<QGroupBox*>(QStringLiteral("settingsOnlineGroup"))
      ->setTitle(text("Online Features"));
  findChild<QGroupBox*>(QStringLiteral("settingsThemeEditorGroup"))
      ->setTitle(text("Theme Editor"));
  findChild<QGroupBox*>(QStringLiteral("settingsPrivacyGroup"))
      ->setTitle(text("Privacy"));
  const auto setFieldLabel = [](QFormLayout* form, QWidget* field,
                                const QString& value) {
    if (auto* label = qobject_cast<QLabel*>(form->labelForField(field)))
      label->setText(value);
  };
  setFieldLabel(m_appearanceForm, m_locale, text("Language"));
  setFieldLabel(m_appearanceForm, m_theme, text("Theme"));
  findChild<QPushButton*>(QStringLiteral("settingsImportSkin"))
      ->setText(text("Import .orskin"));
  m_simd->setText(text("SIMD mode"));
  m_verify->setText(text("Verify after conversion"));
  m_deleteSource->setText(text("Delete source after conversion"));
  findChild<QLabel*>(QStringLiteral("settingsOnlinePrivacy"))
      ->setText(text("All features are opt-in. No data is collected without your consent."));
  m_retroAchievements->setText(text("Enable RetroAchievements hash check"));
  m_hasheous->setText(text("Enable Hasheous hash lookup"));
  m_hasheous->setToolTip(text("Identifies games by transmitting the ROM SHA-1 to hasheous.org. Off by default; only your file hash is sent."));
  m_crashReporting->setText(text("Send anonymous crash reports (Sentry)"));
  m_crashDescription->setText(
      text("Off by default. Only the OpenROM version, operating system, "
           "architecture, and anonymized stack traces are sent. File paths, "
           "ROM names, usernames, and command-line arguments are removed."));
  setFieldLabel(m_editorForm, m_skinName, text("Theme Name"));
  setFieldLabel(m_editorForm, m_background, text("Background"));
  setFieldLabel(m_editorForm, m_surface, text("Surface"));
  setFieldLabel(m_editorForm, m_accent, text("Accent"));
  setFieldLabel(m_editorForm, m_text, text("Text Primary"));
  setFieldLabel(m_editorForm, m_font, text("Choose Font"));
  findChild<QPushButton*>(QStringLiteral("themeEditorPreview"))
      ->setText(text("Live Preview"));
  findChild<QPushButton*>(QStringLiteral("themeEditorExport"))
      ->setText(text("Export .orskin"));
}

void SettingsPage::setDefaultToggles(bool simd, bool verifyAfter,
                                     bool deleteSource) {
  const QSignalBlocker simdBlocker(m_simd);
  const QSignalBlocker verifyBlocker(m_verify);
  const QSignalBlocker deleteBlocker(m_deleteSource);
  m_simd->setChecked(simd);
  m_verify->setChecked(verifyAfter);
  m_deleteSource->setChecked(deleteSource);
}

void SettingsPage::selectTheme(const QString& theme) {
  const int index = m_theme->findData(theme);
  if (index < 0) return;
  const QSignalBlocker blocker(m_theme);
  m_theme->setCurrentIndex(index);
}

void SettingsPage::setSkinPath(const QString& path) {
  if (path.isEmpty()) return;
  const QString skinData = QStringLiteral("skin:") + path;
  int index = m_theme->findData(skinData);
  if (index < 0) {
    m_theme->addItem(QStringLiteral("Imported: %1").arg(QFileInfo(path).fileName()),
                     skinData);
    index = m_theme->count() - 1;
  }
  const QSignalBlocker blocker(m_theme);
  m_theme->setCurrentIndex(index);
}

QString SettingsPage::retroAchievementsUsername() const {
  return m_raUsername->text().trimmed();
}

QString SettingsPage::retroAchievementsApiKey() const {
  return m_raApiKey->text().trimmed();
}

QJsonObject SettingsPage::themeManifest() const {
  QJsonObject colors{{QStringLiteral("background"), m_background->text().trimmed()},
                     {QStringLiteral("surface"), m_surface->text().trimmed()},
                     {QStringLiteral("card"), m_surface->text().trimmed()},
                     {QStringLiteral("accent"), m_accent->text().trimmed()},
                     {QStringLiteral("accentSecondary"), m_accent->text().trimmed()},
                     {QStringLiteral("text"), m_text->text().trimmed()},
                     {QStringLiteral("border"), QStringLiteral("#343947")}};
  QJsonObject legacy{{QStringLiteral("sidebarBg"), m_surface->text().trimmed()},
                     {QStringLiteral("terminalBg"), QStringLiteral("#0a0c11")},
                     {QStringLiteral("terminalText"), QStringLiteral("#a9f5bd")},
                     {QStringLiteral("fontFamily"), m_font->text().trimmed()}};
  return QJsonObject{{QStringLiteral("specVersion"), 2},
                     {QStringLiteral("name"), m_skinName->text().trimmed()},
                     {QStringLiteral("colors"), colors},
                     {QStringLiteral("openrom"), legacy},
                     {QStringLiteral("borderRadius"), 12}};
}

void SettingsPage::persistOnlinePreferences() {
  QSettings settings;
  settings.setValue(QStringLiteral("online/retroAchievementsEnabled"),
                    m_retroAchievements->isChecked());
  settings.setValue(QStringLiteral("online/retroAchievementsUsername"),
                    m_raUsername->text().trimmed());
  settings.setValue(QStringLiteral("online/hasheousEnabled"), m_hasheous->isChecked());
  emit onlinePreferencesChanged(m_retroAchievements->isChecked(),
      m_hasheous->isChecked(), m_raUsername->text().trimmed(),
      m_raApiKey->text().trimmed());
}
