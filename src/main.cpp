#include <QApplication>
#include <QStyleFactory>

#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setStyle(QStyleFactory::create("Fusion"));

    app.setStyleSheet(R"(
        /*Base*/
        QWidget {
            background-color: #0b0f14;
            color: #e6e6e6;
            font-size: 13px;
        }

        QLabel#Title {
            color: #ff6a00;
            font-size: 26px;
            font-weight: 800;
        }

        QLabel#SectionHeader {
            color: #ff6a00;
            font-weight: 700;
            font-size: 14px;
            margin-top: 8px;
        }

        QLabel#Muted {
            color: #9aa4ad;
        }

        /*Buttons*/
        QPushButton {
            background-color: #141b24;
            border: 1px solid #273244;
            border-radius: 10px;
            padding: 10px 14px;
            font-weight: 600;
        }

        QPushButton:hover {
            border: 1px solid #ff6a00;
        }

        QPushButton:pressed {
            background-color: #101621;
        }

        QPushButton#Primary {
            background-color: #ff6a00;
            border: 1px solid #ff6a00;
            color: #0b0f14;
            font-weight: 800;
        }

        QPushButton#Primary:hover {
            background-color: #ff7f2a;
            border-color: #ff7f2a;
        }

        QPushButton:disabled {
            background-color: #0f141c;
            border: 1px solid #1b2433;
            color: #5c6b7a;
        }

        /*Stepper buttons*/
        QPushButton#SpinStep {
            background-color: #141b24;
            border: 1px solid #273244;
            border-radius: 6px;
            padding: 0px;
            font-weight: 900;
            color: #ff6a00;
        }

        QPushButton#SpinStep:hover {
            border: 1px solid #ff6a00;
        }

        QPushButton#SpinStep:pressed {
            background-color: #101621;
        }

        /*Inputs*/
        QLineEdit, QComboBox, QTextEdit, QSpinBox, QDoubleSpinBox {
            background-color: #101621;
            border: 1px solid #273244;
            border-radius: 8px;
            padding: 8px;
        }

        QLineEdit:focus, QComboBox:focus, QTextEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus {
            border: 1px solid #ff6a00;
        }

        /*Lists*/
        QListWidget {
            background-color: #0f141c;
            border: 1px solid #273244;
            border-radius: 10px;
            padding: 6px;
        }

        QListWidget::item {
            padding: 8px;
            border-radius: 8px;
        }

        QListWidget::item:selected {
            background-color: #141b24;
            border: 1px solid #ff6a00;
        }

        /*Toolbars*/
        QToolBar {
            background: #0b0f14;
            border: none;
        }

        QToolButton {
            background: transparent;
            border: none;
            color: #e6e6e6;
            padding: 6px 10px;
            border-radius: 8px;
        }

        QToolButton:hover {
            background: #141b24;
            color: #ff6a00;
        }
    )");

    MainWindow w;
    w.show();

    return app.exec();
}
