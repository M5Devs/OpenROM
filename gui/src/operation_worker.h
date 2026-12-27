#pragma once

#include <QObject>
#include <QString>

#include <functional>

class OperationWorker : public QObject {
  Q_OBJECT
 public:
  explicit OperationWorker(std::function<QString()> operation);

 public slots:
  void run();

 signals:
  void finished(bool success, const QString& message);

 private:
  std::function<QString()> m_operation;
};
