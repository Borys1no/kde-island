#include <QGuiApplication>
#include <QQuickView>
#include <QColor>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQuickView window;

    window.setTitle("KDE Island");
    window.setColor(QColor("#111111"));
    window.setWidth(600);
    window.setHeight(400);

    window.show();

    return app.exec();
}