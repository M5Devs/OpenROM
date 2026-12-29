#include "main_window.h"
#include "openrom.h"

#include <QApplication>
#include <QCheckBox>
#include <QCoreApplication>
#include <QIcon>
#include <QLocale>
#include <QDesktopServices>
#include <QMessageBox>
#include <QPushButton>
#include <QSettings>
#include <QUrl>

class OpenRomUrlHandler : public QObject {
  Q_OBJECT
 public:
  explicit OpenRomUrlHandler(MainWindow* window) : m_window(window) {}

 public slots:
  void openUrl(const QUrl& url) { m_window->handleDeepLink(url.toString()); }

 private:
  MainWindow* m_window;
};

int main(int argc, char* argv[]) {
  QApplication application(argc, argv);
  QCoreApplication::setApplicationName(QStringLiteral("OpenROM"));
  QApplication::setApplicationDisplayName(QStringLiteral("OpenROM"));
  QCoreApplication::setOrganizationName(QStringLiteral("M5Devs"));
  QCoreApplication::setOrganizationDomain(QStringLiteral("github.com/M5Devs"));
  QCoreApplication::setApplicationVersion(QStringLiteral(OPENROM_QT_VERSION));
  QApplication::setWindowIcon(QIcon(QStringLiteral(":/openrom.png")));

  const QString systemLocale = QLocale::system().name();
  const QString fallbackLocale = systemLocale.startsWith(QStringLiteral("ar"))
      ? QStringLiteral("ar") : QStringLiteral("en");
  const QString locale = QSettings().value(QStringLiteral("ui/locale"),
                                            fallbackLocale).toString();
  MainWindow window(locale);

  // Strict opt-in: ask once, and only ever start Sentry when the user opted in
  // and the build carries a DSN.
  if (openrom_crash_reporting_asked() == 0) {
    QMessageBox consent(&window);
    consent.setWindowTitle(
        QCoreApplication::translate("OpenROM", "Crash Reporting"));
    consent.setIcon(QMessageBox::Question);
    consent.setText(
        QCoreApplication::translate("OpenROM", "Help improve OpenROM?"));
    consent.setInformativeText(QCoreApplication::translate(
        "OpenROM",
        "Send anonymous crash reports? Reports include only the OpenROM "
        "version, operating system, architecture, and anonymized stack "
        "traces. File paths, ROM names, usernames, and command-line arguments "
        "are removed. You can change this later in Settings → Privacy."));
    QPushButton* noThanks = consent.addButton(
        QCoreApplication::translate("OpenROM", "No thanks"),
        QMessageBox::RejectRole);
    QPushButton* enable = consent.addButton(
        QCoreApplication::translate("OpenROM", "Enable Crash Reporting"),
        QMessageBox::AcceptRole);
    consent.setDefaultButton(noThanks);
    consent.exec();
    const bool optedIn = consent.clickedButton() == enable;
    openrom_set_crash_reporting_enabled(optedIn ? 1 : 0);
    openrom_set_crash_reporting_asked(1);
    // The settings page was built before the prompt, so sync its toggle.
    if (auto* toggle = window.findChild<QCheckBox*>(
            QStringLiteral("settingsCrashReporting"))) {
      toggle->setChecked(optedIn);
    }
  }
  openrom_init_crash_reporting();

  OpenRomUrlHandler urlHandler(&window);
  QDesktopServices::setUrlHandler(QStringLiteral("openrom"), &urlHandler,
                                  "openUrl");
  for (const QString& argument : QCoreApplication::arguments()) {
    if (argument.startsWith(QStringLiteral("openrom://"))) {
      window.handleDeepLink(argument);
      break;
    }
  }
  window.show();
  return application.exec();
}

#include "main.moc"
