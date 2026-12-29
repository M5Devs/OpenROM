#pragma once

#include <QJsonObject>
#include <QWidget>

class QCheckBox;
class QComboBox;
class QFormLayout;
class QLabel;
class QLineEdit;
class ThemeEngine;

class SettingsPage : public QWidget {
  Q_OBJECT
 public:
  explicit SettingsPage(ThemeEngine* themeEngine, QString initialLocale,
                        QString initialSkin, QWidget* parent = nullptr);
  QString retroAchievementsUsername() const;
  QString retroAchievementsApiKey() const;
  bool exportSkinBundle(const QString& path, QString* error = nullptr) const;
  void retranslateUi();
  void setDefaultToggles(bool simd, bool verifyAfter, bool deleteSource);
  void selectTheme(const QString& theme);
  void setSkinPath(const QString& path);

 signals:
  void localeChanged(const QString& locale);
  void themeChanged(const QString& theme);
  void skinImported(const QString& path);
  void defaultTogglesChanged(bool simd, bool verifyAfter, bool deleteSource);
  void onlinePreferencesChanged(bool retroAchievements, bool hasheous,
                                const QString& username,
                                const QString& apiKey);
  void crashReportingChanged(bool enabled);

 private:
  QJsonObject themeManifest() const;
  void persistOnlinePreferences();
  ThemeEngine* m_themeEngine = nullptr;
  QString m_initialSkin;
  QComboBox* m_locale = nullptr;
  QComboBox* m_theme = nullptr;
  QCheckBox* m_simd = nullptr;
  QCheckBox* m_verify = nullptr;
  QCheckBox* m_deleteSource = nullptr;
  QCheckBox* m_retroAchievements = nullptr;
  QCheckBox* m_hasheous = nullptr;
  QCheckBox* m_crashReporting = nullptr;
  QLabel* m_crashDescription = nullptr;
  QLineEdit* m_raUsername = nullptr;
  QLineEdit* m_raApiKey = nullptr;
  QLineEdit* m_skinName = nullptr;
  QLineEdit* m_background = nullptr;
  QLineEdit* m_surface = nullptr;
  QLineEdit* m_accent = nullptr;
  QLineEdit* m_text = nullptr;
  QLineEdit* m_font = nullptr;
  QFormLayout* m_appearanceForm = nullptr;
  QFormLayout* m_editorForm = nullptr;
};
