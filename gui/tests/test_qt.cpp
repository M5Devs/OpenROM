#include "about_page.h"
#include "conversion_worker.h"
#include "core_bridge.h"
#include "main_window.h"
#include "openrom.h"
#include "plugin_action_panel.h"
#include "plugin_hub_page.h"
#include "plugin_store.h"
#include "settings_page.h"
#include "theme_engine.h"

#include <QApplication>
#include <QFile>
#include <QGroupBox>
#include <QJsonDocument>
#include <QProcess>
#include <QTemporaryDir>
#include <QTabWidget>
#include <QFileInfo>
#include <QDir>
#include <QFrame>
#include <QListWidget>
#include <QPlainTextEdit>
#include <QScrollArea>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QFileDialog>
#include <QDialogButtonBox>
#include <QDialog>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QUrl>
#include <QLabel>
#include <QComboBox>
#include <QSettings>
#include <QTableWidget>
#include <QToolButton>
#include <QSignalSpy>
#include <QStackedWidget>
#include <QTimer>
#include <QCheckBox>
#include <QtTest>

#include <fstream>

class OpenRomQtTests : public QObject {
  Q_OBJECT

 private slots:
  void skinManifestGeneratesQss();
  void orsSkinArchiveLoads();
  void translationsMatchQtCatalogs();
  void coreBridgeDetectsAndPlansPresets();
  void conversionWorkerStreamsDetailedLogs();
  void phaseTwoPagesExposeToolsSyncAndPatcherTabs();
  void shellUsesIconSidebarAndFriendlyLabels();
  void cardLayoutsUseStructuredWidgets();
  void aboutPageShowsFullPageWithOfficialLinks();
  void pluginCardsDoNotClipLongRoutesOrDescriptions();
  void patchQueueRowsUseCardsAndInlineRemove();
  void themeQuickActionCyclesThemes();
  void droppingRomShowsFileListAndEnablesConvert();
  void mameAuditDialogShowsMissingChipDetails();
  void syncBridgeReturnsStorageEstimate();
  void phaseTwoCoreToolsAndPatcherBridge();
  void arabicLocaleUsesRightToLeftLayout();
  void localeSelectorsOfferEveryCatalog();
  void pluginCatalogRequiresSafeDownloadMetadata();
  void pluginActionPanelRendersV3AndRunsAction();
  void themeEditorExportsSkinAndSettingsPersist();
  void settingsPersistCrashReportingToggle();
  void openRomDeepLinkRoutesToPluginMarketplace();
};

void OpenRomQtTests::skinManifestGeneratesQss() {
  ThemeEngine theme;
  const QJsonObject manifest{
      {"specVersion", 2},
      {"colors", QJsonObject{{"background", "#101020"}, {"accent", "#ff00aa"},
                              {"text", "#ffffff"}}},
      {"ui", QJsonObject{{"borderRadius", 18}}},
      {"openrom", QJsonObject{{"fontFamily", "Consolas"}}}};
  const QString qss = theme.qssFromManifest(manifest);
  QVERIFY(qss.contains(QStringLiteral("#101020")));
  QVERIFY(qss.contains(QStringLiteral("#ff00aa")));
  QVERIFY(qss.contains(QStringLiteral("18px")));
  QVERIFY(qss.contains(QStringLiteral("Consolas")));
  QVERIFY(!qss.contains(QStringLiteral("%10")));
  QVERIFY(!qss.contains(QStringLiteral("%11")));
  QVERIFY(!qss.contains(QStringLiteral("background-image")));
  QVERIFY(theme.builtInQss(QStringLiteral("Cyberpunk"))
              .contains(QStringLiteral("#ff2ea6")));
}

void OpenRomQtTests::orsSkinArchiveLoads() {
  QTemporaryDir directory;
  QVERIFY(directory.isValid());
  const QString manifestPath = directory.filePath(QStringLiteral("skin.json"));
  QFile manifest(manifestPath);
  QVERIFY(manifest.open(QIODevice::WriteOnly));
  manifest.write(R"({"specVersion":2,"colors":{"background":"#121212","accent":"#00ff88"}})");
  manifest.close();
  const QString zipPath = directory.filePath(QStringLiteral("test.zip"));
  const int result = QProcess::execute(
      QStringLiteral(OPENROM_PYTHON),
      {QStringLiteral("-c"),
       QStringLiteral("import sys,zipfile; z=zipfile.ZipFile(sys.argv[1],'w'); "
                      "z.write(sys.argv[2],'skin.json'); z.close()"),
       zipPath, manifestPath});
  QCOMPARE(result, 0);
  const QString skinPath = directory.filePath(QStringLiteral("test.orskin"));
  QVERIFY(QFile::rename(zipPath, skinPath));
  ThemeEngine theme;
  const QString qss = theme.loadSkin(skinPath);
  QVERIFY(qss.contains(QStringLiteral("#121212")));
  QVERIFY(qss.contains(QStringLiteral("#00ff88")));
}

void OpenRomQtTests::translationsMatchQtCatalogs() {
  QProcess validator;
  validator.start(QStringLiteral(OPENROM_PYTHON),
                  {QStringLiteral(OPENROM_TRANSLATION_CHECKER)});
  QVERIFY2(validator.waitForFinished(30000),
           qPrintable(validator.errorString()));
  QCOMPARE(validator.exitCode(), 0);
  QVERIFY(validator.readAllStandardOutput().contains(
      "12 locales, 512 shared strings"));
}

void OpenRomQtTests::coreBridgeDetectsAndPlansPresets() {
  CoreBridge bridge;
  const QString fixture = QStringLiteral(OPENROM_REPO_ROOT) +
                          QStringLiteral("/core/tests/fixtures/smoke.iso");
  DetectedRom detected;
  QString error;
  QVERIFY2(bridge.detect(fixture, &detected, &error), qPrintable(error));
  QCOMPARE(detected.format, QStringLiteral("ISO"));
  QVERIFY(!detected.platform.isEmpty());

  const QStringList presets = bridge.presets();
  QVERIFY(presets.contains(QStringLiteral("PCSX2 (PS2)")));
  QString target;
  QVERIFY2(bridge.presetPlan(QStringLiteral("duckstation"),
                             QStringLiteral("PlayStation"), QStringLiteral("CUE"),
                             &target, &error),
           qPrintable(error));
  QCOMPARE(target, QStringLiteral("CHD"));
}

void OpenRomQtTests::conversionWorkerStreamsDetailedLogs() {
#ifdef _WIN32
  QSKIP("The mock tool is a POSIX shell script.");
#else
  QTemporaryDir directory;
  QVERIFY(directory.isValid());
  const QString scriptPath = directory.filePath(QStringLiteral("mock_maxcso"));
  QFile script(scriptPath);
  QVERIFY(script.open(QIODevice::WriteOnly));
  script.write(
      "#!/bin/sh\n"
      "echo 'mock stdout: encoding image'\n"
      "echo 'mock stderr: warning line' >&2\n"
      "out=\"\"\n"
      "prev=\"\"\n"
      "for a in \"$@\"; do\n"
      "  if [ \"$prev\" = \"-o\" ]; then out=\"$a\"; fi\n"
      "  prev=\"$a\"\n"
      "done\n"
      "if [ -n \"$out\" ]; then printf 'mock-cso-data' > \"$out\"; fi\n"
      "exit 0\n");
  script.close();
  QVERIFY(script.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                                QFileDevice::ExeOwner | QFileDevice::ReadGroup |
                                QFileDevice::ExeGroup | QFileDevice::ReadOther |
                                QFileDevice::ExeOther));
  qputenv("OPENROM_MAXCSO", scriptPath.toUtf8());

  const QString fixture = QStringLiteral(OPENROM_REPO_ROOT) +
                          QStringLiteral("/core/tests/fixtures/smoke.iso");
  ConversionSettings settings;
  settings.outputDirectory = directory.path();
  settings.targetFormat = QStringLiteral("CSO");
  settings.preset = QStringLiteral("manual");
  ConversionWorker worker({fixture}, settings);
  QSignalSpy logSpy(&worker, &ConversionWorker::logMessage);
  QSignalSpy finishedSpy(&worker, &ConversionWorker::finished);
  worker.run();

  QCOMPARE(finishedSpy.count(), 1);
  QVERIFY(finishedSpy.first().at(0).toBool());
  QVERIFY(logSpy.count() > 0);
  QString text;
  for (const QList<QVariant>& args : logSpy) text += args.at(0).toString() + QLatin1Char('\n');
  QVERIFY2(text.contains(QStringLiteral("[ROUTE] ISO -> CSO")), qPrintable(text));
  QVERIFY2(text.contains(QStringLiteral("[CMD]")), qPrintable(text));
  QVERIFY2(text.contains(QStringLiteral("mock stdout: encoding image")),
           qPrintable(text));
  QVERIFY2(text.contains(QStringLiteral("[stderr] mock stderr: warning line")),
           qPrintable(text));
  QVERIFY2(text.contains(QStringLiteral("[OUTPUT]")), qPrintable(text));
  QVERIFY2(text.contains(QStringLiteral("[SIZE] Input")), qPrintable(text));
  qunsetenv("OPENROM_MAXCSO");
#endif
}

void OpenRomQtTests::phaseTwoPagesExposeToolsSyncAndPatcherTabs() {
  MainWindow window(QStringLiteral("en"));
  auto* tools = window.findChild<QTabWidget*>(QStringLiteral("toolsTabs"));
  auto* patcher = window.findChild<QTabWidget*>(QStringLiteral("patcherTabs"));
  auto* plugins = window.findChild<QTabWidget*>(QStringLiteral("pluginHubTabs"));
  QVERIFY(tools);
  QVERIFY(patcher);
  QVERIFY(plugins);
  QCOMPARE(tools->count(), 6);
  QCOMPARE(patcher->count(), 3);
  QCOMPARE(plugins->count(), 3);
  QVERIFY(window.findChild<QWidget*>(QStringLiteral("syncPage")));
  QVERIFY(window.findChild<QListWidget*>(QStringLiteral("patchQueue")));
  QVERIFY(window.findChild<QPlainTextEdit*>(QStringLiteral("watchLog")));
}

void OpenRomQtTests::shellUsesIconSidebarAndFriendlyLabels() {
  MainWindow window(QStringLiteral("en"));
  const auto navButtons = window.findChildren<QPushButton*>(
      QStringLiteral("navButton"));
  QCOMPARE(navButtons.size(), 8);
  int checked = 0;
  for (QPushButton* button : navButtons) {
    if (button->isCheckable() && button->isChecked()) ++checked;
  }
  QCOMPARE(checked, 1);

  auto* dropZone = window.findChild<QPushButton*>(QStringLiteral("dropZone"));
  auto* mascot = window.findChild<QLabel*>(QStringLiteral("mascot"));
  auto* verify = window.findChild<QCheckBox*>(QStringLiteral("verifyToggle"));
  auto* remove = window.findChild<QCheckBox*>(QStringLiteral("deleteToggle"));
  auto* convert = window.findChild<QPushButton*>(QStringLiteral("primaryButton"));
  auto* browse = window.findChild<QPushButton*>(QStringLiteral("secondaryButton"));
  auto* fileList = window.findChild<QListWidget*>(QStringLiteral("romList"));
  QVERIFY(dropZone);
  QVERIFY(mascot);
  QVERIFY(verify);
  QVERIFY(remove);
  QVERIFY(convert);
  QVERIFY(browse);
  QVERIFY(fileList);
  QVERIFY(!dropZone->isHidden());
  QVERIFY(!mascot->isHidden());
  QVERIFY(fileList->isHidden());
  QVERIFY(!verify->text().contains(QStringLiteral("--")));
  QVERIFY(!remove->text().contains(QStringLiteral("--")));
  QVERIFY(convert->text().contains(QStringLiteral("Convert")));
  QVERIFY(browse->text().contains(QStringLiteral("Browse")));
}

void OpenRomQtTests::cardLayoutsUseStructuredWidgets() {
  MainWindow window(QStringLiteral("en"));
  auto* storeScroll = window.findChild<QScrollArea*>(
      QStringLiteral("pluginStoreScroll"));
  auto* storeGrid = window.findChild<QWidget*>(
      QStringLiteral("pluginStoreGrid"));
  auto* search = window.findChild<QLineEdit*>(QStringLiteral("pluginSearch"));
  auto* categoryPills = window.findChild<QWidget*>(
      QStringLiteral("pluginCategoryPills"));
  auto* webStore = window.findChild<QPushButton*>(
      QStringLiteral("pluginOpenWebStore"));
  auto* settings = window.findChild<QWidget*>(
      QStringLiteral("settingsContent"));
  QVERIFY(storeScroll);
  QVERIFY(storeGrid);
  QVERIFY(search);
  QVERIFY(!search->placeholderText().isEmpty());
  QVERIFY(categoryPills);
  QVERIFY(webStore);
  QVERIFY(settings);
  QVERIFY(settings->maximumWidth() <= 1040);

  for (const char* name : {"toolsContent", "syncContent", "patcherContent"}) {
    auto* content = window.findChild<QWidget*>(QString::fromLatin1(name));
    QVERIFY2(content, name);
    QVERIFY(content->maximumWidth() <= 1040);
  }

  for (const char* name : {"runPatchQueueButton", "applyPatchButton",
                           "buildPatchButton", "startSyncButton"}) {
    auto* button = window.findChild<QPushButton*>(QString::fromLatin1(name));
    QVERIFY2(button, name);
    QCOMPARE(button->property("role").toString(), QStringLiteral("primary"));
  }
}

void OpenRomQtTests::aboutPageShowsFullPageWithOfficialLinks() {
  MainWindow window(QStringLiteral("en"));
  auto* about = window.findChild<AboutPage*>();
  auto* stack = window.findChild<QStackedWidget*>(QStringLiteral("mainPages"));
  QVERIFY(about);
  QVERIFY(stack);
  QPushButton* aboutButton = nullptr;
  for (QPushButton* button :
       window.findChildren<QPushButton*>(QStringLiteral("navButton"))) {
    if (button->toolTip() == QStringLiteral("About")) {
      aboutButton = button;
      break;
    }
  }
  QVERIFY(aboutButton);
  QVERIFY(aboutButton->isCheckable());
  QTest::mouseClick(aboutButton, Qt::LeftButton);
  QCOMPARE(stack->currentWidget(), static_cast<QWidget*>(about));

  auto* build = about->findChild<QLabel*>(QStringLiteral("aboutBuildLabel"));
  QVERIFY(build);
  QVERIFY(build->text().contains(QStringLiteral(OPENROM_QT_VERSION)));
  QVERIFY(build->text().contains(QString::fromUtf8(openrom_version())));
  QVERIFY(about->findChild<QGroupBox*>(QStringLiteral("aboutLinksGroup")));
  QVERIFY(about->findChild<QGroupBox*>(QStringLiteral("aboutSupportGroup")));
  QVERIFY(about->findChild<QGroupBox*>(QStringLiteral("aboutCreditsGroup")));

  const QList<QPair<QString, QString>> links = {
      {QStringLiteral("aboutLinkWebsite"), QStringLiteral("https://openrom.dpdns.org")},
      {QStringLiteral("aboutLinkMarketplace"),
       QStringLiteral("https://store.openrom.dpdns.org")},
      {QStringLiteral("aboutLinkDocumentation"),
       QStringLiteral("https://docs.openrom.dpdns.org")},
      {QStringLiteral("aboutLinkPrivacy"),
       QStringLiteral("https://docs.openrom.dpdns.org/project/security/")},
      {QStringLiteral("aboutLinkGitHub"),
       QStringLiteral("https://github.com/M5Devs/OpenROM")},
      {QStringLiteral("aboutLinkOrganization"),
       QStringLiteral("https://github.com/OpenROMs")}};
  for (const auto& link : links) {
    auto* button = about->findChild<QPushButton*>(link.first);
    QVERIFY2(button, qPrintable(link.first));
    QCOMPARE(button->property("aboutLinkUrl").toString(), link.second);
  }
  QVERIFY(about->findChild<QPushButton*>(QStringLiteral("aboutLinkSponsors"))
              ->property("aboutLinkUrl").toString()
              .startsWith(QStringLiteral("https://github.com/sponsors/")));
  QVERIFY(about->findChild<QPushButton*>(QStringLiteral("aboutLinkDonatr"))
              ->property("aboutLinkUrl").toString()
              .startsWith(QStringLiteral("https://donatr.ee/")));
  QCOMPARE(about->findChild<QPushButton*>(QStringLiteral("aboutLinkCommunity"))
               ->property("aboutLinkUrl").toString(),
           QStringLiteral("https://github.com/M5Devs/OpenROM/issues"));
  QVERIFY(about->findChild<QPushButton*>(QStringLiteral("aboutLinkFunding")));
}

void OpenRomQtTests::pluginCardsDoNotClipLongRoutesOrDescriptions() {
  ThemeEngine theme;
  PluginHubPage page{QString()};
  page.setStyleSheet(theme.builtInQss(QStringLiteral("Gaming")));
  page.resize(1400, 820);
  page.show();
  const QByteArray payload = R"({
    "plugins": [
      {"id":"clip-check","name":"Nintendo 3DS Toolkit","version":"9.9.9",
       "category":"Nintendo","publisherName":"M5 Dev","downloads":12345,
       "description":"Decrypt, convert, rebuild, inspect, and verify Nintendo 3DS images. This intentionally long description must wrap onto several lines without losing its final words or clipping the card.",
       "routes":["ISO -> WUA","WUD -> Loadiine","3DS -> 3DS-Decrypted"]}
    ]
  })";
  page.setCatalogData(payload);
  QTest::qWait(120);
  const auto cards = page.findChildren<QFrame*>(QStringLiteral("pluginCard"));
  QCOMPARE(cards.size(), 1);
  auto* card = cards.first();
  auto* description =
      card->findChild<QLabel*>(QStringLiteral("pluginCardDescription"));
  QVERIFY(description);
  QVERIFY2(description->height() + 1 >=
               description->heightForWidth(description->width()),
           qPrintable(QStringLiteral("description %1px < required %2px")
                          .arg(description->height())
                          .arg(description->heightForWidth(description->width()))));
  const auto routes =
      card->findChildren<QLabel*>(QStringLiteral("pluginRoutePill"));
  QCOMPARE(routes.size(), 3);
  for (QLabel* route : routes) {
    QVERIFY2(route->width() + 1 >= route->sizeHint().width(),
             qPrintable(QStringLiteral("route '%1' %2px < %3px")
                            .arg(route->text())
                            .arg(route->width())
                            .arg(route->sizeHint().width())));
  }
  page.hide();
}

void OpenRomQtTests::patchQueueRowsUseCardsAndInlineRemove() {
  MainWindow window(QStringLiteral("en"));
  window.show();
  QTemporaryDir directory;
  QVERIFY(directory.isValid());
  const QString patchPath = directory.filePath(QStringLiteral("sample patch.bps"));
  QFile patch(patchPath);
  QVERIFY(patch.open(QIODevice::WriteOnly));
  patch.write("BPS1");
  patch.close();
  auto* queue = window.findChild<QListWidget*>(QStringLiteral("patchQueue"));
  QVERIFY(queue);
  window.addPatchQueuePaths(QStringList{patchPath});
  QCOMPARE(queue->count(), 1);
  auto* card = queue->itemWidget(queue->item(0));
  QVERIFY(card);
  QCOMPARE(card->objectName(), QStringLiteral("patchQueueCard"));
  QCOMPARE(queue->item(0)->data(Qt::UserRole).toString(), patchPath);
  auto* format = card->findChild<QLabel*>(QStringLiteral("formatPill"));
  QCOMPARE(format->text(), QStringLiteral("BPS"));
  auto* remove = card->findChild<QToolButton*>(
      QStringLiteral("patchQueueRemoveButton"));
  QVERIFY(remove);
  QTest::mouseClick(remove, Qt::LeftButton);
  QCOMPARE(queue->count(), 0);
  window.hide();
}

void OpenRomQtTests::themeQuickActionCyclesThemes() {
  QSettings settings;
  settings.setValue(QStringLiteral("ui/theme"), QStringLiteral("Gaming"));
  settings.remove(QStringLiteral("ui/skinPath"));
  MainWindow window(QStringLiteral("en"));
  const auto navButtons = window.findChildren<QPushButton*>(
      QStringLiteral("navButton"));
  QPushButton* themeButton = nullptr;
  for (QPushButton* button : navButtons) {
    if (button->toolTip() == QStringLiteral("Theme")) {
      themeButton = button;
      break;
    }
  }
  QVERIFY(themeButton);
  QTest::mouseClick(themeButton, Qt::LeftButton);
  QCOMPARE(QSettings().value(QStringLiteral("ui/theme")).toString(),
           QStringLiteral("Cyberpunk"));
  QVERIFY(qApp->styleSheet().contains(QStringLiteral("#ff2ea6")));
}

void OpenRomQtTests::droppingRomShowsFileListAndEnablesConvert() {
  const QString fixture = QStringLiteral(OPENROM_REPO_ROOT) +
                          QStringLiteral("/core/tests/fixtures/smoke.iso");
  QVERIFY(QFileInfo::exists(fixture));
  MainWindow window(QStringLiteral("en"));
  window.setAttribute(Qt::WA_DontShowOnScreen);
  window.show();
  QTest::qWait(20);
  auto* convert = window.findChild<QPushButton*>(QStringLiteral("primaryButton"));
  auto* fileList = window.findChild<QListWidget*>(QStringLiteral("romList"));
  QVERIFY(convert);
  QVERIFY(fileList);
  QVERIFY(!convert->isEnabled());
  QVERIFY(fileList->isHidden());

  QMimeData mime;
  mime.setUrls({QUrl::fromLocalFile(fixture)});
  QDragEnterEvent enter(QPoint(20, 20), Qt::CopyAction, &mime, Qt::LeftButton,
                        Qt::NoModifier);
  QApplication::sendEvent(&window, &enter);
  QDropEvent event(QPointF(20, 20), Qt::CopyAction, &mime, Qt::LeftButton,
                   Qt::NoModifier);
  QApplication::sendEvent(&window, &event);

  QVERIFY(!fileList->isHidden());
  QCOMPARE(fileList->count(), 1);
  QVERIFY(convert->isEnabled());
  QWidget* card = fileList->itemWidget(fileList->item(0));
  QVERIFY(card);
  QCOMPARE(card->objectName(), QStringLiteral("romCard"));
  QVERIFY(card->findChild<QLabel*>(QStringLiteral("platformBadge")));
  QWidget* removeButton =
      card->findChild<QWidget*>(QStringLiteral("romRemoveButton"));
  QVERIFY(removeButton);
  QTest::mouseClick(removeButton, Qt::LeftButton);
  QCOMPARE(fileList->count(), 0);
  QVERIFY(fileList->isHidden());
  QVERIFY(!convert->isEnabled());
}

void OpenRomQtTests::mameAuditDialogShowsMissingChipDetails() {
  QTemporaryDir directory;
  QVERIFY(directory.isValid());
  const QString romFolder = directory.filePath(QStringLiteral("roms"));
  QVERIFY(QDir().mkpath(romFolder));
  const QString datPath = directory.filePath(QStringLiteral("mame.xml"));
  QFile dat(datPath);
  QVERIFY(dat.open(QIODevice::WriteOnly));
  dat.write(
      "<?xml version=\"1.0\"?><datafile><header><name>Audit test</name></header>"
      "<machine name=\"sample\"><description>Sample game</description>"
      "<rom name=\"sample.bin\" size=\"1\" crc=\"1234abcd\"/>"
      "</machine></datafile>");
  dat.close();

  MainWindow window(QStringLiteral("en"));
  auto* folderPath = window.findChild<QLineEdit*>(QStringLiteral("datFolderPath"));
  auto* datFilePath = window.findChild<QLineEdit*>(QStringLiteral("datFilePath"));
  auto* auditButton = window.findChild<QPushButton*>(QStringLiteral("mameAuditButton"));
  QVERIFY(folderPath);
  QVERIFY(datFilePath);
  QVERIFY(auditButton);
  folderPath->setText(romFolder);
  datFilePath->setText(datPath);

  bool dialogShown = false;
  bool missingChipShown = false;
  QTimer dialogPoll;
  connect(&dialogPoll, &QTimer::timeout, &window, [&] {
    auto* dialog = window.findChild<QDialog*>(
        QStringLiteral("mameAuditDetailsDialog"));
    if (!dialog) return;
    dialogShown = true;
    auto* table = dialog->findChild<QTableWidget*>(
        QStringLiteral("mameAuditDetailsTable"));
    if (table) {
      for (int row = 0; row < table->rowCount(); ++row) {
        if (table->item(row, 0)->text() == QStringLiteral("sample") &&
            table->item(row, 1)->text() == QStringLiteral("ROM chip") &&
            table->item(row, 2)->text() == QStringLiteral("sample.bin") &&
            table->item(row, 3)->text() == QStringLiteral("1234abcd")) {
          missingChipShown = true;
        }
      }
    }
    dialog->accept();
  });
  dialogPoll.start(10);
  QTest::mouseClick(auditButton, Qt::LeftButton);
  QTRY_VERIFY(dialogShown);
  dialogPoll.stop();
  QVERIFY(missingChipShown);
}

void OpenRomQtTests::syncBridgeReturnsStorageEstimate() {
  QTemporaryDir directory;
  QVERIFY(directory.isValid());
  const QString source = directory.filePath(QStringLiteral("source"));
  const QString target = directory.filePath(QStringLiteral("target"));
  QVERIFY(QDir().mkpath(source));
  OpenRomSyncOptions options{};
  const QByteArray sourceBytes = source.toUtf8();
  const QByteArray targetBytes = target.toUtf8();
  options.source_folder = sourceBytes.constData();
  options.target_folder = targetBytes.constData();
  options.dry_run = 1;
  char* response = openrom_sync_handheld_json(&options);
  QVERIFY(response);
  const QJsonDocument document = QJsonDocument::fromJson(response);
  openrom_free_string(response);
  QVERIFY(document.isObject());
  QVERIFY(document.object().contains(QStringLiteral("estimated_bytes")));
  QVERIFY(document.object().contains(QStringLiteral("free_bytes")));
  QVERIFY(document.object().value(QStringLiteral("success")).toBool());
}

void OpenRomQtTests::phaseTwoCoreToolsAndPatcherBridge() {
  QTemporaryDir directory;
  QVERIFY(directory.isValid());
  const QString originalPath = directory.filePath(QStringLiteral("original.rom"));
  const QString modifiedPath = directory.filePath(QStringLiteral("modified.rom"));
  const QString patchPath = directory.filePath(QStringLiteral("change.ips"));
  const QString outputPath = directory.filePath(QStringLiteral("patched.rom"));
  QFile original(originalPath);
  QVERIFY(original.open(QIODevice::WriteOnly));
  QCOMPARE(original.write(QByteArray::fromHex("01020304")), qint64(4));
  original.close();
  QFile modified(modifiedPath);
  QVERIFY(modified.open(QIODevice::WriteOnly));
  QCOMPARE(modified.write(QByteArray::fromHex("01090304")), qint64(4));
  modified.close();

  OpenRomHashResult hash{};
  const QByteArray originalBytes = originalPath.toUtf8();
  QVERIFY(openrom_hash_file(originalBytes.constData(), &hash));
  QVERIFY(hash.crc32[0]);
  OpenRomPatchBuildResult built{};
  const QByteArray modifiedBytes = modifiedPath.toUtf8();
  const QByteArray patchBytes = patchPath.toUtf8();
  QVERIFY2(openrom_build_patch(originalBytes.constData(), modifiedBytes.constData(),
                               patchBytes.constData(), "IPS", "test", 0,
                               &built, nullptr, nullptr),
           openrom_last_error());
  OpenRomPatchChainOptions options{};
  const char* patches[] = {patchBytes.constData()};
  OpenRomPatchChainResult applied{};
  const QByteArray outputBytes = outputPath.toUtf8();
  QVERIFY2(openrom_patch_chain(originalBytes.constData(), patches, 1,
                               outputBytes.constData(), &options, &applied),
           openrom_last_error());
  QFile result(outputPath);
  QVERIFY(result.open(QIODevice::ReadOnly));
  QCOMPARE(result.readAll(), QByteArray::fromHex("01090304"));
}

void OpenRomQtTests::arabicLocaleUsesRightToLeftLayout() {
  MainWindow window(QStringLiteral("ar"));
  QCOMPARE(window.layoutDirection(), Qt::RightToLeft);
  QVERIFY(window.findChild<QWidget*>(QStringLiteral("pluginHubTabs")));
  QVERIFY(window.findChild<QWidget*>(QStringLiteral("settingsLocaleSelector")));
  QCOMPARE(window.findChild<QWidget*>(QStringLiteral("settingsLocaleSelector"))
               ->layoutDirection(),
           Qt::RightToLeft);
  qApp->setLayoutDirection(Qt::LeftToRight);
}

void OpenRomQtTests::localeSelectorsOfferEveryCatalog() {
  // Catalog files are the source of truth: every shipped .ts must be
  // selectable, and no selector may offer a locale that has no catalog.
  QDir i18nDir(QStringLiteral(OPENROM_REPO_ROOT) + QStringLiteral("/gui/i18n"));
  QVERIFY2(i18nDir.exists(), qPrintable(i18nDir.absolutePath()));
  QStringList expected;
  const QStringList tsFiles =
      i18nDir.entryList({QStringLiteral("openrom_*.ts")}, QDir::Files, QDir::Name);
  for (const QString& file : tsFiles) {
    QString locale = QFileInfo(file).completeBaseName();
    locale.remove(QStringLiteral("openrom_"));
    expected << locale;
  }
  QVERIFY(!expected.isEmpty());

  const auto offered = [](const QComboBox* box) {
    QStringList codes;
    for (int i = 0; i < box->count(); ++i) codes << box->itemData(i).toString();
    return codes;
  };

  MainWindow window(QStringLiteral("en"));
  auto* mainSelector = window.findChild<QComboBox*>(QStringLiteral("mainLocaleSelector"));
  QVERIFY(mainSelector);
  QStringList mainCodes = offered(mainSelector);
  mainCodes.sort();
  QStringList sortedExpected = expected;
  sortedExpected.sort();
  QCOMPARE(mainCodes, sortedExpected);

  ThemeEngine engine;
  SettingsPage page(&engine, QStringLiteral("en"), QString());
  auto* settingsSelector =
      page.findChild<QComboBox*>(QStringLiteral("settingsLocaleSelector"));
  QVERIFY(settingsSelector);
  QStringList settingsCodes = offered(settingsSelector);
  settingsCodes.sort();
  QCOMPARE(settingsCodes, sortedExpected);
}

void OpenRomQtTests::pluginCatalogRequiresSafeDownloadMetadata() {
  const QByteArray payload = R"({
    "plugins": [
      {"id":"safe-plugin","name":"Safe Plugin","version":"1.0.0",
       "category":"utility","description":"Example","readme":"# Safe",
       "publisherName":"Example","downloads":1234,"icon":"safe.png",
       "downloadUrl":"https://plugins.example/safe.orplug",
       "sha256":"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
       "platforms":["windows","linux"],"routes":["ISO -> WUA"]},
      {"id":"insecure","name":"Insecure","version":"1.0.0",
       "downloadUrl":"http://plugins.example/bad.orplug",
       "sha256":"bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"},
      {"id":"metadata-only","name":"Metadata only","version":"1.0.0"}
    ]
  })";
  QList<PluginStoreEntry> entries;
  QString error;
  QVERIFY2(PluginStoreCatalog::parse(payload, &entries, &error), qPrintable(error));
  QCOMPARE(entries.size(), 3);
  QCOMPARE(entries.first().id, QStringLiteral("safe-plugin"));
  QVERIFY(entries.first().installable);
  QCOMPARE(entries.first().platforms.size(), 2);
  QCOMPARE(entries.first().routes, QStringList{QStringLiteral("ISO -> WUA")});
  QCOMPARE(entries.first().downloads, 1234);
  QCOMPARE(entries.first().readme, QStringLiteral("# Safe"));
  QCOMPARE(entries.first().icon, QStringLiteral("safe.png"));
  QVERIFY(!entries.at(1).installable);
  QVERIFY(!entries.at(2).installable);
  QVERIFY(!PluginStoreCatalog::parse(QByteArray("{"), &entries, &error));
  QVERIFY(!error.isEmpty());
}

void OpenRomQtTests::pluginActionPanelRendersV3AndRunsAction() {
#ifdef _WIN32
  QSKIP("V3 Python plugin action test currently runs on POSIX CI.");
#else
  QTemporaryDir directory;
  QVERIFY(directory.isValid());
  const QString pluginDir = directory.filePath(QStringLiteral("python-ui"));
  QVERIFY(QDir().mkpath(QDir(pluginDir).filePath(QStringLiteral("scripts"))));
  const QString scriptPath = QDir(pluginDir).filePath(QStringLiteral("scripts/verify.py"));
  QFile script(scriptPath);
  QVERIFY(script.open(QIODevice::WriteOnly));
  QCOMPARE(script.write("import pathlib, sys\npathlib.Path(sys.argv[1]).write_text('|'.join(sys.argv[2:]))\n"),
           qint64(81));
  script.close();
  const QString manifestPath = QDir(pluginDir).filePath(QStringLiteral("plugin.json"));
  QFile manifest(manifestPath);
  QVERIFY(manifest.open(QIODevice::WriteOnly));
  const QByteArray manifestJson = R"({
    "schemaVersion":3,"id":"python-ui","name":"Python UI","version":"1.0.0",
    "publisher":{"id":"local","name":"Local"},
    "actions":[{"id":"run","execution":{"kind":"python",
      "runtime":{"name":"python","version":">=3.11"},
      "entrypoint":"scripts/verify.py",
      "args":[{"kind":"field","field":"report"},
              {"kind":"literal","value":"--input"},
              {"kind":"field","field":"input"}]}}],
    "ui":{"title":"Python UI","tabs":[{"id":"main","label":"Main",
      "sections":[{"title":"Fields","elements":[
        {"type":"filePicker","id":"input","label":"Input","required":true},
        {"type":"folderPicker","id":"folder","label":"Folder"},
        {"type":"dropdown","id":"mode","label":"Mode","options":[
          {"value":"fast","label":"Fast"}]},
        {"type":"checkbox","id":"enabled","label":"Enabled"},
        {"type":"textField","id":"report","label":"Report","required":true},
        {"type":"note","text":"Local script"},
        {"type":"button","id":"go","label":"Run","action":"run"}]}]}]}}
  )";
  QCOMPARE(manifest.write(manifestJson), qint64(manifestJson.size()));
  manifest.close();

  PluginActionPanel panel(directory.path(), QStringLiteral("python-ui"));
  QString error;
  QVERIFY2(panel.load(&error), qPrintable(error));
  QCOMPARE(panel.findChild<QTabWidget*>(QStringLiteral("pluginUiTabs"))->count(), 1);
  QVERIFY(panel.findChild<QLabel*>(QStringLiteral("pluginTrustWarning")));
  auto* input = panel.findChild<QLineEdit*>(QStringLiteral("pluginField_input"));
  auto* report = panel.findChild<QLineEdit*>(QStringLiteral("pluginField_report"));
  QVERIFY(input);
  QVERIFY(report);
  const QString inputPath = directory.filePath(QStringLiteral("input.rom"));
  const QString reportPath = directory.filePath(QStringLiteral("report.txt"));
  QFile inputFile(inputPath);
  QVERIFY(inputFile.open(QIODevice::WriteOnly));
  inputFile.write("rom");
  inputFile.close();
  input->setText(inputPath);
  report->setText(reportPath);

  QSignalSpy completed(&panel, &PluginActionPanel::actionCompleted);
  QTimer::singleShot(0, [] {
    auto* warning = qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
    if (warning) {
      for (QAbstractButton* button : warning->buttons()) {
        if (button->text() == QStringLiteral("Run")) {
          button->click();
          return;
        }
      }
    }
  });
  QTest::mouseClick(panel.findChild<QPushButton*>(QStringLiteral("pluginAction_run")),
                    Qt::LeftButton);
  QTRY_COMPARE_WITH_TIMEOUT(completed.count(), 1, 15000);
  QVERIFY(completed.takeFirst().at(1).toBool());
  QFile reportFile(reportPath);
  QVERIFY(reportFile.open(QIODevice::ReadOnly));
  QCOMPARE(reportFile.readAll(), QByteArray("--input|") + inputPath.toUtf8());
#endif
}

void OpenRomQtTests::themeEditorExportsSkinAndSettingsPersist() {
  QTemporaryDir settingsDir;
  QTemporaryDir outputDir;
  QVERIFY(settingsDir.isValid());
  QVERIFY(outputDir.isValid());
  QSettings::setPath(QSettings::IniFormat, QSettings::UserScope,
                     settingsDir.path());
  QSettings::setDefaultFormat(QSettings::IniFormat);
  MainWindow window(QStringLiteral("en"));
  auto* simdDefault =
      window.findChild<QCheckBox*>(QStringLiteral("settingsSimdDefault"));
  QVERIFY(simdDefault);
  simdDefault->setChecked(true);
  QCOMPARE(QSettings().value(QStringLiteral("conversion/simd")).toBool(), true);
  auto* settingsLocale =
      window.findChild<QComboBox*>(QStringLiteral("settingsLocaleSelector"));
  QVERIFY(settingsLocale);
  settingsLocale->setCurrentIndex(settingsLocale->findData(QStringLiteral("ar")));
  QCOMPARE(QSettings().value(QStringLiteral("ui/locale")).toString(),
           QStringLiteral("ar"));
  QCOMPARE(window.layoutDirection(), Qt::RightToLeft);
  auto* accent =
      window.findChild<QLineEdit*>(QStringLiteral("themeEditorAccent"));
  auto* preview =
      window.findChild<QPushButton*>(QStringLiteral("themeEditorPreview"));
  QVERIFY(accent);
  QVERIFY(preview);
  accent->setText(QStringLiteral("#123abc"));
  QTest::mouseClick(preview, Qt::LeftButton);
  QVERIFY(qApp->styleSheet().contains(QStringLiteral("#123abc")));

  const QString skinPath = outputDir.filePath(QStringLiteral("custom.orskin"));
  auto* settingsPage = window.findChild<SettingsPage*>();
  QVERIFY(settingsPage);
  QString exportError;
  QVERIFY2(settingsPage->exportSkinBundle(skinPath, &exportError),
           qPrintable(exportError));
  QVERIFY(QFileInfo::exists(skinPath));
  ThemeEngine theme;
  QVERIFY(theme.loadSkin(skinPath).contains(QStringLiteral("#123abc")));
}

void OpenRomQtTests::settingsPersistCrashReportingToggle() {
  const int previousEnabled = openrom_crash_reporting_enabled();
  const int previousAsked = openrom_crash_reporting_asked();
  openrom_set_crash_reporting_enabled(0);
  openrom_set_crash_reporting_asked(0);

  ThemeEngine theme;
  SettingsPage page(&theme, QStringLiteral("en"), QString());
  auto* toggle = page.findChild<QCheckBox*>(
      QStringLiteral("settingsCrashReporting"));
  QVERIFY(toggle);
  QVERIFY(page.findChild<QGroupBox*>(QStringLiteral("settingsPrivacyGroup")));
  QVERIFY(!toggle->isChecked());

  QSignalSpy changed(&page, &SettingsPage::crashReportingChanged);
  toggle->setChecked(true);
  QCOMPARE(openrom_crash_reporting_enabled(), 1);
  QCOMPARE(openrom_crash_reporting_asked(), 1);
  QCOMPARE(changed.count(), 1);

  toggle->setChecked(false);
  QCOMPARE(openrom_crash_reporting_enabled(), 0);
  QCOMPARE(changed.count(), 2);

  openrom_set_crash_reporting_enabled(previousEnabled);
  openrom_set_crash_reporting_asked(previousAsked);
}

void OpenRomQtTests::openRomDeepLinkRoutesToPluginMarketplace() {
  MainWindow window(QStringLiteral("en"));
  auto* page = window.findChild<PluginHubPage*>();
  auto* stack = window.findChild<QStackedWidget*>(QStringLiteral("mainPages"));
  QVERIFY(page);
  QVERIFY(stack);
  window.handleDeepLink(QStringLiteral("openrom://plugin/sample-plugin"));
  QCOMPARE(stack->currentWidget(), static_cast<QWidget*>(page));
}

QTEST_MAIN(OpenRomQtTests)
#include "test_qt.moc"
