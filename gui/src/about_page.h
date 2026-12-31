#pragma once

#include <QColor>
#include <QWidget>

class QGroupBox;
class QLabel;
class QPushButton;

class AboutPage : public QWidget {
  Q_OBJECT
 public:
  explicit AboutPage(QWidget* parent = nullptr);

  void retranslateUi();
  void setThemeColors(const QColor& accent, const QColor& text);

 private:
  QLabel* m_logo = nullptr;
  QLabel* m_mascot = nullptr;
  QLabel* m_title = nullptr;
  QLabel* m_tagline = nullptr;
  QLabel* m_build = nullptr;
  QGroupBox* m_linksGroup = nullptr;
  QGroupBox* m_supportGroup = nullptr;
  QGroupBox* m_creditsGroup = nullptr;
  QLabel* m_supportBody = nullptr;
  QLabel* m_creditLead = nullptr;
  QLabel* m_creditCommunity = nullptr;
  QLabel* m_creditTools = nullptr;
  QPushButton* m_website = nullptr;
  QPushButton* m_marketplace = nullptr;
  QPushButton* m_documentation = nullptr;
  QPushButton* m_privacy = nullptr;
  QPushButton* m_github = nullptr;
  QPushButton* m_organization = nullptr;
  QPushButton* m_sponsors = nullptr;
  QPushButton* m_donatr = nullptr;
  QPushButton* m_community = nullptr;
  QPushButton* m_funding = nullptr;
};
