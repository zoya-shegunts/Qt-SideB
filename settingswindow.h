#ifndef SETTINGSWINDOW_H
#define SETTINGSWINDOW_H

#include <QWidget>

class QLabel;
class QFrame;
class ToggleSwitch;

class SettingsWindow : public QWidget
{
    Q_OBJECT
public:
    explicit SettingsWindow(QWidget *parent = nullptr);

signals:
    void darkMode(bool checked);

private:
    QLabel* m_title;
    QLabel* m_appearanceTitle;
    QLabel* m_shoppingTitle;
    QLabel* m_notificationsTitle;

    ToggleSwitch* m_toggles[6];

    QLabel* m_settingsLabels[6];

    void create();
    void layout();
    void connections();
};

#endif // SETTINGSWINDOW_H
