#include "about_page.h"

#include "openrom.h"
#include "ui_icons.h"

#include <QCoreApplication>
#include <QDesktopServices>
#include <QFrame>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QPushButton>
#include <QScrollArea>
#include <QUrl>
#include <QVariant>
#include <QVBoxLayout>
#include <QtGlobal>

namespace {
QString text(const char* source) {
  return QCoreApplication::translate("OpenROM", source);
}

QString mnemonicText(const char* source) {
  return text(source).replace(QLatin1Char('&'), QLatin1String("&&"));
}

QPushButton* makeLink(const QString& label, const QString& url,
                      const char* objectName, QWidget* parent) {
  auto* button = new QPushButton(label, parent);
  button->setObjectName(QString::fromLatin1(objectName));
  button->setProperty("role", QStringLiteral("ghost"));
  button->setProperty("aboutLinkUrl", url);
  button->setToolTip(url);
  button->setCursor(Qt::PointingHandCursor);
  button->setMinimumHeight(36);
  QObject::connect(button, &QPushButton::clicked, button,
                   [url] { QDesktopServices::openUrl(QUrl(url)); });
  return button;
}
}

AboutPage::AboutPage(QWidget* parent) : QWidget(parent) {
  setObjectName(QStringLiteral("aboutPage"));
  auto* outer = new QVBoxLayout(this);
  outer->setContentsMargins(0, 0, 0, 0);
  auto* scroll = new QScrollArea(this);
  scroll->setWidgetResizable(true);
  scroll->setFrameShape(QFrame::NoFrame);
  auto* holder = new QWidget(scroll);
  auto* holderLayout = new QHBoxLayout(holder);
  holderLayout->setContentsMargins(24, 20, 24, 20);
  holderLayout->setSpacing(0);
  auto* content = new QWidget(holder);
  content->setObjectName(QStringLiteral("aboutContent"));
  content->setMinimumWidth(640);
  content->setMaximumWidth(1040);
  auto* root = new QVBoxLayout(content);
  root->setContentsMargins(0, 0, 0, 0);
  root->setSpacing(12);
  holderLayout->addWidget(content, 1, Qt::AlignHCenter);

  auto* hero = new QFrame(content);
  hero->setObjectName(QStringLiteral("aboutHeroCard"));
  auto* heroLayout = new QHBoxLayout(hero);
  heroLayout->setContentsMargins(28, 24, 28, 24);
  heroLayout->setSpacing(24);
  m_logo = new QLabel(hero);
  m_logo->setObjectName(QStringLiteral("aboutLogo"));
  m_logo->setFixedSize(112, 112);
  m_logo->setAlignment(Qt::AlignCenter);
  heroLayout->addWidget(m_logo);
  m_mascot = new QLabel(hero);
  m_mascot->setObjectName(QStringLiteral("aboutMascot"));
  m_mascot->setFixedSize(104, 104);
  m_mascot->setAlignment(Qt::AlignCenter);
  m_mascot->setPixmap(QPixmap(QStringLiteral(":/openrom.png"))
                          .scaled(m_mascot->size(), Qt::KeepAspectRatio,
                                  Qt::SmoothTransformation));
  heroLayout->addWidget(m_mascot);

  auto* heroText = new QVBoxLayout;
  heroText->setSpacing(6);
  m_title = new QLabel(hero);
  m_title->setObjectName(QStringLiteral("pageTitle"));
  m_tagline = new QLabel(hero);
  m_tagline->setObjectName(QStringLiteral("brandSubtitle"));
  m_build = new QLabel(hero);
  m_build->setObjectName(QStringLiteral("aboutBuildLabel"));
  m_build->setWordWrap(true);
  heroText->addWidget(m_title);
  heroText->addWidget(m_tagline);
  heroText->addWidget(m_build);
  auto* badges = new QHBoxLayout;
  badges->setSpacing(6);
  for (const QString& badgeText :
       {QStringLiteral("C++17"), QStringLiteral("Qt ") + QString::fromLatin1(QT_VERSION_STR),
        QStringLiteral("GPL-3.0")}) {
    auto* badge = new QLabel(badgeText, hero);
    badge->setObjectName(QStringLiteral("aboutBadge"));
    badge->setAlignment(Qt::AlignCenter);
    badges->addWidget(badge);
  }
  badges->addStretch(1);
  heroText->addLayout(badges);
  heroText->addStretch(1);
  heroLayout->addLayout(heroText, 1);
  root->addWidget(hero);

  m_linksGroup = new QGroupBox(content);
  m_linksGroup->setObjectName(QStringLiteral("aboutLinksGroup"));
  auto* links = new QGridLayout(m_linksGroup);
  links->setHorizontalSpacing(8);
  links->setVerticalSpacing(4);
  m_website = makeLink(QString(), QStringLiteral("https://openrom.dpdns.org"),
                       "aboutLinkWebsite", m_linksGroup);
  m_marketplace = makeLink(QString(), QStringLiteral("https://store.openrom.dpdns.org"),
                           "aboutLinkMarketplace", m_linksGroup);
  m_documentation = makeLink(QString(), QStringLiteral("https://docs.openrom.dpdns.org"),
                             "aboutLinkDocumentation", m_linksGroup);
  m_privacy = makeLink(QString(),
                       QStringLiteral("https://docs.openrom.dpdns.org/project/security/"),
                       "aboutLinkPrivacy", m_linksGroup);
  m_github = makeLink(QString(), QStringLiteral("https://github.com/M5Devs/OpenROM"),
                      "aboutLinkGitHub", m_linksGroup);
  m_organization = makeLink(QString(), QStringLiteral("https://github.com/OpenROMs"),
                            "aboutLinkOrganization", m_linksGroup);
  links->addWidget(m_website, 0, 0);
  links->addWidget(m_marketplace, 0, 1);
  links->addWidget(m_documentation, 1, 0);
  links->addWidget(m_privacy, 1, 1);
  links->addWidget(m_github, 2, 0);
  links->addWidget(m_organization, 2, 1);
  root->addWidget(m_linksGroup);

  m_supportGroup = new QGroupBox(content);
  m_supportGroup->setObjectName(QStringLiteral("aboutSupportGroup"));
  auto* support = new QVBoxLayout(m_supportGroup);
  support->setSpacing(8);
  m_supportBody = new QLabel(m_supportGroup);
  m_supportBody->setWordWrap(true);
  support->addWidget(m_supportBody);
  auto* supportLinks = new QGridLayout;
  supportLinks->setHorizontalSpacing(8);
  supportLinks->setVerticalSpacing(4);
  m_sponsors = makeLink(QString(), QStringLiteral("https://github.com/sponsors/m5devs"),
                        "aboutLinkSponsors", m_supportGroup);
  m_donatr = makeLink(QString(), QStringLiteral("https://donatr.ee/m5dev"),
                    "aboutLinkDonatr", m_supportGroup);
  m_community = makeLink(QString(), QStringLiteral("https://github.com/M5Devs/OpenROM/issues"),
                         "aboutLinkCommunity", m_supportGroup);
  m_funding = makeLink(
      QString(),
      QStringLiteral("https://github.com/M5Devs/OpenROM/blob/main/.github/FUNDING.yml"),
      "aboutLinkFunding", m_supportGroup);
  supportLinks->addWidget(m_sponsors, 0, 0);
  supportLinks->addWidget(m_donatr, 0, 1);
  supportLinks->addWidget(m_community, 1, 0);
  supportLinks->addWidget(m_funding, 1, 1);
  support->addLayout(supportLinks);
  root->addWidget(m_supportGroup);

  m_creditsGroup = new QGroupBox(content);
  m_creditsGroup->setObjectName(QStringLiteral("aboutCreditsGroup"));
  auto* credits = new QVBoxLayout(m_creditsGroup);
  credits->setSpacing(6);
  m_creditLead = new QLabel(m_creditsGroup);
  m_creditLead->setWordWrap(true);
  m_creditCommunity = new QLabel(m_creditsGroup);
  m_creditCommunity->setWordWrap(true);
  m_creditTools = new QLabel(m_creditsGroup);
  m_creditTools->setWordWrap(true);
  for (QLabel* label : {m_creditLead, m_creditCommunity, m_creditTools})
    label->setObjectName(QStringLiteral("aboutCredit"));
  credits->addWidget(m_creditLead);
  credits->addWidget(m_creditCommunity);
  credits->addWidget(m_creditTools);
  root->addWidget(m_creditsGroup);
  root->addStretch(1);

  scroll->setWidget(holder);
  outer->addWidget(scroll);

  setThemeColors(QColor(QStringLiteral("#7c5cff")),
                 QColor(QStringLiteral("#f0f2f8")));
  retranslateUi();
}

void AboutPage::setThemeColors(const QColor& accent, const QColor& textColor) {
  if (m_logo)
    m_logo->setPixmap(makeHexagonLogo(104, accent, textColor));
}

void AboutPage::retranslateUi() {
  if (!m_title) return;
  m_title->setText(text("OpenROM"));
  m_tagline->setText(text("Universal ROM Conversion Suite"));
  m_build->setText(
      QStringLiteral("%1 %2  ·  %3 %4  ·  C++17  ·  Qt %5")
          .arg(text("Version"), QStringLiteral(OPENROM_QT_VERSION), text("Core"),
               QString::fromUtf8(openrom_version()),
               QString::fromLatin1(QT_VERSION_STR)));
  m_linksGroup->setTitle(text("Official Links"));
  m_website->setText(text("Website"));
  m_marketplace->setText(text("Marketplace"));
  m_documentation->setText(text("Documentation"));
  m_privacy->setText(mnemonicText("Privacy & Security"));
  m_github->setText(text("GitHub"));
  m_organization->setText(text("OpenROMs Org"));
  m_supportGroup->setTitle(mnemonicText("Support & Donations"));
  m_supportBody->setText(
      text("OpenROM is free and open source. If it saves you time, you can support development."));
  m_sponsors->setText(text("GitHub Sponsors"));
  m_donatr->setText(QStringLiteral("Donatr.ee"));
  m_community->setText(text("Community Support"));
  m_funding->setText(text("Funding options"));
  m_creditsGroup->setTitle(mnemonicText("Credits & Open Source Attributions"));
  m_creditLead->setText(text("M5 Dev — Lead development and design"));
  m_creditCommunity->setText(
      text("OpenROM contributors — Code, translations, and testing"));
  m_creditTools->setText(
      text("Built with C++17, Qt, 7-Zip, maxcso, chdman, and nintool."));
}
