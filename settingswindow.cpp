#include "settingswindow.h"

#include <QLabel>
#include <QFrame>
#include <QCheckBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSettings>
#include "toggleswitch.h"

SettingsWindow::SettingsWindow(QWidget *parent)
    : QWidget{parent}
{

    QSettings settings("SideB", "SideB");
    bool startupAnimation = settings.value("startupAnimation", true).toBool();

    create();
    layout();

    m_toggles[0]->setChecked(startupAnimation);

    connections();

    setStyleSheet(R"(
        QLabel{
            font-family: "Futura";
        }
    )");
}

void SettingsWindow::create(){

    QString labelStyle = R"(
    QLabel {
        font-weight: Bold;
        font-size: 20px;
    }
)";
    m_title = new QLabel("Settings");
    m_title->setStyleSheet("font-weight: Bold;"
                           "font-size: 40px;");

    m_appearanceTitle = new QLabel("Appearance");
    m_appearanceTitle->setStyleSheet(labelStyle);
    m_shoppingTitle = new QLabel("Shopping");
    m_shoppingTitle->setStyleSheet(labelStyle);
    m_notificationsTitle = new QLabel("Notifications");
    m_notificationsTitle->setStyleSheet(labelStyle);

    for (int i = 0; i < 6; i++) {
        m_toggles[i] = new ToggleSwitch();
        m_settingsLabels[i] = new QLabel();
    }

    QStringList settingsLabel = {
        "Startup animation",
        "Dark mode",
        "Order confirmation",
        "New album releases",
        "Wishlist updates",
        "Order updates"
    };

    for (int i = 0; i < 6; i++) {
        m_settingsLabels[i]->setText(settingsLabel[i]);
    }

    QSettings settings("SideB", "SideB");

    m_toggles[0]->setChecked(settings.value("startupAnimation", true).toBool());
    qDebug() << settings.value("startupAnimation", true).toBool();
    m_toggles[1]->setChecked(false);
    m_toggles[2]->setChecked(true);
    m_toggles[3]->setChecked(true);
    m_toggles[4]->setChecked(true);
    m_toggles[5]->setChecked(true);
}

void SettingsWindow::layout(){
    QHBoxLayout* hbars[6];
    QFrame* hframe[6];
    for(int i = 0; i < 6; i++) {
        hframe[i] = new QFrame;
        hframe[i]->setStyleSheet("background-color: #c0b0c4;"
                                 "border-radius: 10px;");
        hbars[i] = new QHBoxLayout(hframe[i]);
    }


    for(int i = 0; i < 6; i++){
        hbars[i]->addWidget(m_settingsLabels[i]);
        hbars[i]->addWidget(m_toggles[i]);
    }

    QVBoxLayout* mainLyt = new QVBoxLayout(this);
    mainLyt->addWidget(m_title);

    mainLyt->addWidget(m_appearanceTitle);
    mainLyt->addWidget(hframe[0]);
    mainLyt->addWidget(hframe[1]);
    mainLyt->addWidget(m_shoppingTitle);
    mainLyt->addWidget(hframe[2]);
    mainLyt->addWidget(hframe[3]);
    mainLyt->addWidget(m_notificationsTitle);
    mainLyt->addWidget(hframe[4]);
    mainLyt->addWidget(hframe[5]);

}

void SettingsWindow::connections(){
    connect(m_toggles[0], &ToggleSwitch::toggled, this, [](bool checked) {
            QSettings settings("SideB", "SideB");
            settings.setValue("startupAnimation", checked);
    });

    connect(m_toggles[1], &ToggleSwitch::toggled, this, [this](bool checked){
        emit darkMode(checked);
    });


}
\
