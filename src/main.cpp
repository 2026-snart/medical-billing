#include <QApplication>
#include <QMessageBox>
#include <QSplashScreen>
#include <QPixmap>
#include <QPainter>
#include <QFont>
#include <QTimer>
#include "MainWindow.h"
#include "Database.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // ── Splash Screen ──────────────────────────────────────────────
    QPixmap splash(520, 300);
    splash.fill(Qt::transparent);

    QPainter painter(&splash);
    painter.setRenderHint(QPainter::Antialiasing);

    // Background rounded rect
    painter.setBrush(QColor("#1a73a7"));
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(0, 0, 520, 300, 16, 16);

    // Accent bar at bottom
    painter.setBrush(QColor("#16a085"));
    painter.drawRoundedRect(0, 260, 520, 40, 0, 0);

    // Cross symbol (medical)
    painter.setBrush(QColor(255,255,255,60));
    painter.drawRoundedRect(225, 60, 70, 20, 4, 4);   // horizontal
    painter.drawRoundedRect(250, 40, 20, 60, 4, 4);   // vertical

    // Title
    painter.setPen(Qt::white);
    QFont title("Arial", 22, QFont::Bold);
    painter.setFont(title);
    painter.drawText(QRect(0, 130, 520, 40), Qt::AlignCenter, "Medical Billing System");

    // Subtitle
    QFont sub("Arial", 11);
    painter.setFont(sub);
    painter.setPen(QColor("#d0eaf7"));
    painter.drawText(QRect(0, 172, 520, 28), Qt::AlignCenter, "Patient Management & Invoice Generator");

    // Footer
    QFont foot("Arial", 9);
    painter.setFont(foot);
    painter.setPen(QColor("#a8d8ea"));
    painter.drawText(QRect(0, 268, 520, 24), Qt::AlignCenter, "Loading, please wait...");

    painter.end();

    QSplashScreen *splashWin = new QSplashScreen(splash);
    splashWin->show();
    app.processEvents();
    // ───────────────────────────────────────────────────────────────

    if (!Database::open()) {
        splashWin->close();
        QMessageBox::critical(nullptr, "Database Error",
            "Could not open billing.db. Make sure the program folder is writable.");
        return 1;
    }

    MainWindow *window = new MainWindow();

    // Show splash for 2.5 seconds then open main window
    QTimer::singleShot(2500, [=]() {
        splashWin->finish(window);
        window->show();
        delete splashWin;
    });

    int result = app.exec();
    Database::close();
    return result;
}
