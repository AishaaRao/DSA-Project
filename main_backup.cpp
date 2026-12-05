
#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("GSRMS - Government Service Request Management System");
    window.resize(600, 400);

    QVBoxLayout *layout = new QVBoxLayout(&window);

    QLabel *title = new QLabel("Welcome to GSRMS");
    title->setStyleSheet("font-size: 28px; font-weight: bold;");

    layout->addWidget(title);

    window.show();

    return app.exec();
}
