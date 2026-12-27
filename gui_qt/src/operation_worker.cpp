#include "operation_worker.h"

#include <exception>

OperationWorker::OperationWorker(std::function<QString()> operation)
    : m_operation(std::move(operation)) {}

void OperationWorker::run() {
  try {
    emit finished(true, m_operation());
  } catch (const std::exception& error) {
    emit finished(false, QString::fromUtf8(error.what()));
  }
}
