#include "mainwindow.h"
#include <QLabel>
#include <QStackedWidget>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("Cinema Booking"));
    resize(900, 600);

    pages = new QStackedWidget(this);
    setCentralWidget(pages);

    addPlaceholder(QStringLiteral("Sign-in / sign-up  (lead)"));
    addPlaceholder(QStringLiteral("Admin: Dashboard, Management, Reports"));
    addPlaceholder(QStringLiteral("Customer: Browse, Booking, My Bookings"));
}

void MainWindow::addPlaceholder(const QString& text) {
    // Proves AppState loaded the backend data; delete when the real screen replaces this page.
    QString info = QStringLiteral("%1\n\nLoaded %2 movies, %3 shows, %4 bookings, %5 users.")
                       .arg(text).arg(state.movie_count).arg(state.show_count)
                       .arg(state.booking_count).arg(state.user_count);
    auto* label = new QLabel(info, pages);
    label->setAlignment(Qt::AlignCenter);
    pages->addWidget(label);
}
