#include "plugin_action_panel.h"

#include "openrom.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QFileDialog>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QTabWidget>
#include <QThread>
#include <QStandardPaths>
#include <QVBoxLayout>

#include <algorithm>

namespace {
QString cString(const char* value) {
  return QString::fromUtf8(value ? value : "");
}

class PluginActionWorker : public QObject {
  Q_OBJECT
 public:
  QString pluginsDirectory;
  QString pluginId;
  QString actionId;
  QString fieldsJson;
  QString outputDirectory;

 signals:
  void progress(double percent);
  void logLine(const QString& line);
  void finished(const QString& actionId, bool success, const QString& message);

 public slots:
  void run() {
    if (!QDir().mkpath(outputDirectory)) {
      emit finished(actionId, false,
                    QStringLiteral("Could not create the plugin output directory."));
      return;
    }
    OpenRomPluginActionResult result{};
    const auto progressCallback = [](double percent, void* context) {
      emit static_cast<PluginActionWorker*>(context)->progress(percent);
    };
    const auto logCallback = [](const char* line, void* context) {
      emit static_cast<PluginActionWorker*>(context)->logLine(cString(line));
    };
    const int ok = openrom_run_plugin_action(
        pluginsDirectory.toUtf8().constData(), pluginId.toUtf8().constData(),
        actionId.toUtf8().constData(), fieldsJson.toUtf8().constData(),
        outputDirectory.toUtf8().constData(), &result, progressCallback,
        logCallback, this);
    const QString message = ok && result.success
        ? cString(result.output_path)
        : cString(result.error);
    emit finished(actionId, ok != 0 && result.success, message);
  }
};
}  // namespace

PluginActionPanel::PluginActionPanel(QString pluginsDirectory, QString pluginId,
                                     QWidget* parent)
    : QWidget(parent),
      m_pluginsDirectory(std::move(pluginsDirectory)),
      m_pluginId(std::move(pluginId)),
      m_rootLayout(new QVBoxLayout(this)) {
  m_rootLayout->setContentsMargins(8, 8, 8, 8);
  setObjectName(QStringLiteral("pluginActionPanel"));
}

PluginActionPanel::~PluginActionPanel() {
  if (m_thread) {
    m_thread->quit();
    m_thread->wait();
  }
}

bool PluginActionPanel::load(QString* error) {
  char* raw = openrom_plugin_inspect_json(
      m_pluginsDirectory.toUtf8().constData(), m_pluginId.toUtf8().constData());
  if (!raw) {
    if (error) *error = QStringLiteral("Core could not inspect this plugin.");
    return false;
  }
  QJsonParseError parseError{};
  const QJsonDocument document =
      QJsonDocument::fromJson(QByteArray(raw), &parseError);
  openrom_free_string(raw);
  if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
    if (error) *error = parseError.errorString();
    return false;
  }
  return loadInspection(document.object(), error);
}

bool PluginActionPanel::loadInspection(const QJsonObject& inspection,
                                      QString* error) {
  const QJsonObject manifest = inspection.value(QStringLiteral("manifest")).toObject();
  QJsonObject ui = inspection.value(QStringLiteral("ui")).toObject();
  if (ui.isEmpty()) ui = manifest.value(QStringLiteral("ui")).toObject();
  if (manifest.value(QStringLiteral("schemaVersion")).toInt() != 3 ||
      ui.value(QStringLiteral("tabs")).toArray().isEmpty()) {
    if (error) *error = QStringLiteral("This plugin does not contain a valid V3 UI.");
    return false;
  }
  clearUi();
  m_inspection = inspection;
  m_fields.clear();
  m_requiredFields.clear();

  const QString title = ui.value(QStringLiteral("title")).toString(
      manifest.value(QStringLiteral("name")).toString(m_pluginId));
  auto* heading = new QLabel(title, this);
  heading->setObjectName(QStringLiteral("pluginTitle"));
  QFont headingFont = heading->font();
  headingFont.setBold(true);
  headingFont.setPointSize(16);
  heading->setFont(headingFont);
  m_rootLayout->addWidget(heading);

  const QJsonArray actions = manifest.value(QStringLiteral("actions")).toArray();
  const bool hasScript = std::any_of(actions.cbegin(), actions.cend(),
      [](const QJsonValue& value) {
        const QString kind = value.toObject().value(QStringLiteral("execution"))
                                 .toObject().value(QStringLiteral("kind")).toString();
        return kind == QStringLiteral("python") ||
               kind == QStringLiteral("javascript") ||
               kind == QStringLiteral("script");
      });
  const QJsonObject publisher = manifest.value(QStringLiteral("publisher")).toObject();
  const bool trusted = publisher.value(QStringLiteral("verified")).toBool() ||
      manifest.value(QStringLiteral("publisherVerified")).toBool();
  if (hasScript || !trusted) {
    auto* warning = new QLabel(
        hasScript ? QStringLiteral("Untrusted plugin: review script actions before running.")
                  : QStringLiteral("Publisher is not verified. Install and run only if trusted."),
        this);
    warning->setObjectName(QStringLiteral("pluginTrustWarning"));
    warning->setWordWrap(true);
    warning->setProperty("warning", true);
    m_rootLayout->addWidget(warning);
  }

  auto* tabs = new QTabWidget(this);
  tabs->setObjectName(QStringLiteral("pluginUiTabs"));
  for (const QJsonValue& tabValue : ui.value(QStringLiteral("tabs")).toArray()) {
    const QJsonObject tab = tabValue.toObject();
    auto* tabPage = new QWidget(tabs);
    auto* tabLayout = new QVBoxLayout(tabPage);
    const QString tabLabel = tab.value(QStringLiteral("label")).toString(
        tab.value(QStringLiteral("id")).toString());
    for (const QJsonValue& sectionValue :
         tab.value(QStringLiteral("sections")).toArray()) {
      const QJsonObject section = sectionValue.toObject();
      auto* group = new QGroupBox(section.value(QStringLiteral("title")).toString(),
                                  tabPage);
      auto* form = new QFormLayout(group);
      const QString description =
          section.value(QStringLiteral("description")).toString();
      if (!description.isEmpty()) {
        auto* note = new QLabel(description, group);
        note->setWordWrap(true);
        form->addRow(note);
      }
      for (const QJsonValue& elementValue :
           section.value(QStringLiteral("elements")).toArray()) {
        const QJsonObject element = elementValue.toObject();
        const QString type = element.value(QStringLiteral("type")).toString();
        const QString id = element.value(QStringLiteral("id")).toString();
        const QString label = element.value(QStringLiteral("label")).toString(id);
        if (type == QStringLiteral("note")) {
          auto* note = new QLabel(element.value(QStringLiteral("text")).toString(label),
                                  group);
          note->setWordWrap(true);
          form->addRow(note);
          continue;
        }
        if (type == QStringLiteral("button")) {
          const QString action = element.value(QStringLiteral("action")).toString();
          auto* button = new QPushButton(label, group);
          button->setObjectName(QStringLiteral("pluginAction_%1").arg(action));
          button->setEnabled(!action.isEmpty());
          connect(button, &QPushButton::clicked, this,
                  [this, action] { runAction(action); });
          form->addRow(button);
          continue;
        }
        if (id.isEmpty()) continue;
        QWidget* editor = nullptr;
        if (type == QStringLiteral("filePicker") ||
            type == QStringLiteral("folderPicker")) {
          auto* row = new QWidget(group);
          auto* rowLayout = new QHBoxLayout(row);
          rowLayout->setContentsMargins(0, 0, 0, 0);
          auto* line = new QLineEdit(row);
          line->setObjectName(QStringLiteral("pluginField_%1").arg(id));
          rowLayout->addWidget(line, 1);
          auto* browse = new QPushButton(QStringLiteral("Browse…"), row);
          rowLayout->addWidget(browse);
          const bool folder = type == QStringLiteral("folderPicker");
          const bool multiple = element.value(QStringLiteral("multiple")).toBool();
          const bool saveMode =
              element.value(QStringLiteral("mode")).toString() == QStringLiteral("save");
          const QStringList extensions = [&element] {
            QStringList result;
            for (const QJsonValue& value :
                 element.value(QStringLiteral("extensions")).toArray())
              if (value.isString()) result.append(value.toString());
            return result;
          }();
          QStringList filePatterns;
          for (const QString& extension : extensions) {
            if (extension.startsWith(QLatin1Char('*')))
              filePatterns.append(extension);
            else if (extension.startsWith(QLatin1Char('.')))
              filePatterns.append(QLatin1Char('*') + extension);
            else
              filePatterns.append(QStringLiteral("*.") + extension);
          }
          connect(browse, &QPushButton::clicked, this, [this, line, folder, multiple,
                                                        saveMode, filePatterns, label] {
            QString selected;
            if (folder) {
              selected = QFileDialog::getExistingDirectory(this, label);
            } else if (multiple) {
              const QString filter = filePatterns.isEmpty()
                  ? QStringLiteral("All files (*)")
                  : QStringLiteral("Files (%1)").arg(filePatterns.join(' '));
              const QStringList paths =
                  QFileDialog::getOpenFileNames(this, label, QString(), filter);
              selected = QJsonDocument(QJsonArray::fromStringList(paths))
                             .toJson(QJsonDocument::Compact);
            } else if (saveMode) {
              const QString filter = filePatterns.isEmpty()
                  ? QStringLiteral("All files (*)")
                  : QStringLiteral("Files (%1)").arg(filePatterns.join(' '));
              selected = QFileDialog::getSaveFileName(this, label, line->text(), filter);
            } else {
              const QString filter = filePatterns.isEmpty()
                  ? QStringLiteral("All files (*)")
                  : QStringLiteral("Files (%1)").arg(filePatterns.join(' '));
              selected = QFileDialog::getOpenFileName(this, label, QString(), filter);
            }
            if (!selected.isEmpty()) line->setText(selected);
          });
          editor = row;
          m_fields.insert(id, line);
        } else if (type == QStringLiteral("dropdown")) {
          auto* combo = new QComboBox(group);
          combo->setObjectName(QStringLiteral("pluginField_%1").arg(id));
          for (const QJsonValue& optionValue :
               element.value(QStringLiteral("options")).toArray()) {
            const QJsonObject option = optionValue.toObject();
            combo->addItem(option.value(QStringLiteral("label"))
                               .toString(option.value(QStringLiteral("value")).toString()),
                           option.value(QStringLiteral("value")).toString());
          }
          editor = combo;
          m_fields.insert(id, combo);
        } else if (type == QStringLiteral("checkbox")) {
          auto* checkbox = new QCheckBox(group);
          checkbox->setObjectName(QStringLiteral("pluginField_%1").arg(id));
          checkbox->setChecked(element.value(QStringLiteral("default")).toBool());
          editor = checkbox;
          m_fields.insert(id, checkbox);
        } else if (type == QStringLiteral("textField")) {
          auto* line = new QLineEdit(group);
          line->setObjectName(QStringLiteral("pluginField_%1").arg(id));
          line->setText(element.value(QStringLiteral("default")).toString());
          editor = line;
          m_fields.insert(id, line);
        } else {
          continue;
        }
        m_requiredFields.insert(id, element.value(QStringLiteral("required")).toBool());
        form->addRow(label, editor);
      }
      tabLayout->addWidget(group);
    }
    tabLayout->addStretch(1);
    tabs->addTab(tabPage, tabLabel);
  }
  m_rootLayout->addWidget(tabs, 1);
  m_progress = new QProgressBar(this);
  m_progress->setObjectName(QStringLiteral("pluginActionProgress"));
  m_progress->setRange(0, 100);
  m_progress->setValue(0);
  m_rootLayout->addWidget(m_progress);
  m_log = new QPlainTextEdit(this);
  m_log->setObjectName(QStringLiteral("pluginActionLog"));
  m_log->setReadOnly(true);
  m_log->setMaximumBlockCount(500);
  m_log->setMaximumHeight(130);
  m_rootLayout->addWidget(m_log);
  if (error) error->clear();
  return true;
}

void PluginActionPanel::clearUi() {
  while (QLayoutItem* item = m_rootLayout->takeAt(0)) {
    if (QWidget* widget = item->widget()) widget->deleteLater();
    delete item;
  }
}

QJsonObject PluginActionPanel::collectFields(QString* missingField) const {
  QJsonObject fields;
  if (missingField) missingField->clear();
  for (auto it = m_fields.cbegin(); it != m_fields.cend(); ++it) {
    const QString id = it.key();
    QWidget* widget = it.value();
    QJsonValue value;
    QString displayValue;
    if (auto* line = qobject_cast<QLineEdit*>(widget)) {
      displayValue = line->text().trimmed();
      if (displayValue.startsWith(QLatin1Char('['))) {
        const QJsonDocument parsed = QJsonDocument::fromJson(displayValue.toUtf8());
        if (parsed.isArray()) value = parsed.array();
        else value = displayValue;
      } else {
        value = displayValue;
      }
    } else if (auto* combo = qobject_cast<QComboBox*>(widget)) {
      value = combo->currentData().toString();
      displayValue = value.toString();
    } else if (auto* checkbox = qobject_cast<QCheckBox*>(widget)) {
      value = checkbox->isChecked();
      displayValue = checkbox->isChecked() ? QStringLiteral("true")
                                           : QStringLiteral("false");
    }
    if (m_requiredFields.value(id) && displayValue.isEmpty() &&
        !(value.isBool() && value.toBool())) {
      if (missingField) *missingField = id;
      return {};
    }
    fields.insert(id, value);
  }
  return fields;
}

void PluginActionPanel::runAction(const QString& actionId) {
  if (m_thread && m_thread->isRunning()) return;
  const QJsonObject manifest = m_inspection.value(QStringLiteral("manifest")).toObject();
  const QJsonArray actions = manifest.value(QStringLiteral("actions")).toArray();
  const auto action = std::find_if(actions.cbegin(), actions.cend(),
      [&actionId](const QJsonValue& value) {
        return value.toObject().value(QStringLiteral("id")).toString() == actionId;
      });
  if (action == actions.cend()) {
    emit actionCompleted(actionId, false, QStringLiteral("Action not found."));
    return;
  }
  const QString kind = action->toObject().value(QStringLiteral("execution"))
                           .toObject().value(QStringLiteral("kind")).toString();
  if (kind == QStringLiteral("python") || kind == QStringLiteral("javascript") ||
      kind == QStringLiteral("script")) {
    QMessageBox warning(this);
    warning.setWindowTitle(QStringLiteral("Script action"));
    warning.setText(QStringLiteral(
        "This action executes a plugin script. Run it only if you trust this plugin."));
    QPushButton* run = warning.addButton(QStringLiteral("Run"),
                                         QMessageBox::AcceptRole);
    warning.addButton(QMessageBox::Cancel);
    warning.setDefaultButton(qobject_cast<QPushButton*>(warning.button(QMessageBox::Cancel)));
    warning.exec();
    if (warning.clickedButton() != run) return;
  }
  QString missing;
  const QJsonObject fields = collectFields(&missing);
  if (!missing.isEmpty()) {
    QMessageBox::warning(this, QStringLiteral("Required field"),
                         QStringLiteral("Please provide a value for “%1”.").arg(missing));
    return;
  }

  m_log->clear();
  m_progress->setValue(0);
  auto* thread = new QThread(this);
  auto* worker = new PluginActionWorker;
  worker->pluginsDirectory = m_pluginsDirectory;
  worker->pluginId = m_pluginId;
  worker->actionId = actionId;
  worker->fieldsJson = QString::fromUtf8(
      QJsonDocument(fields).toJson(QJsonDocument::Compact));
  worker->outputDirectory = QStandardPaths::writableLocation(
      QStandardPaths::AppDataLocation) + QStringLiteral("/plugins-output");
  worker->moveToThread(thread);
  connect(thread, &QThread::started, worker, &PluginActionWorker::run);
  connect(worker, &PluginActionWorker::progress, m_progress,
          [this](double percent) {
            m_progress->setValue(qBound(0, static_cast<int>(percent), 100));
          });
  connect(worker, &PluginActionWorker::logLine, m_log,
          [this](const QString& line) { m_log->appendPlainText(line); });
  connect(worker, &PluginActionWorker::finished, this,
          [this, actionId](const QString&, bool success, const QString& message) {
            m_progress->setValue(success ? 100 : m_progress->value());
            if (!success) m_log->appendPlainText(message);
            emit actionCompleted(actionId, success, message);
          });
  connect(worker, &PluginActionWorker::finished, thread, &QThread::quit);
  connect(thread, &QThread::finished, worker, &QObject::deleteLater);
  connect(thread, &QThread::finished, this, [this, thread] {
    if (m_thread == thread) m_thread = nullptr;
    thread->deleteLater();
  });
  m_thread = thread;
  thread->start();
}

#include "plugin_action_panel.moc"
