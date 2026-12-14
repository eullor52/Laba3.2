#include <QApplication>
#include <QPushButton>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QPushButton button("Привет, Qt!");
    button.resize(250, 80);
    button.show();

    return app.exec();
}
