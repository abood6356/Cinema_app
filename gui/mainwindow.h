#pragma once
#include <QMainWindow>
#include "appstate.h"

class QStackedWidget;

// The window that holds every screen. One page per screen, switched with the signals agreed in the team guide.
// Right now each page is a placeholder label; each owner replaces theirs with a real QWidget subclass.
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    void addPlaceholder(const QString& text);

    AppState state;            // the one copy of all data; screens get it by reference
    QStackedWidget* pages;
};
