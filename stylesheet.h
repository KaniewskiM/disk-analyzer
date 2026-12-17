#ifndef STYLESHEET_H
#define STYLESHEET_H

#include <QString>

const QString DarkModeStyle = R"(
QWidget {
    background-color: #1e1e24;
    color: #e0e0e0;
    font-family: 'Segoe UI', Arial, sans-serif;
    font-size: 13px;
}

QPushButton {
    background-color: #7c4dff;
    color: white;
    border: none;
    border-radius: 6px;
    padding: 8px 16px;
    font-weight: bold;
}

QPushButton:hover {
    background-color: #926bf7;
}

QPushButton:pressed {
    background-color: #6236cc;
}

QPushButton:disabled {
    background-color: #3b3b4a;
    color: #888888;
}

QLineEdit {
    background-color: #2a2a32;
    border: 1px solid #3f3f4a;
    border-radius: 4px;
    padding: 6px;
    color: white;
}

QTreeWidget, QTableWidget {
    background-color: #2a2a32;
    border: 1px solid #3f3f4a;
    border-radius: 6px;
    gridline-color: #3f3f4a;
}

QHeaderView::section {
    background-color: #31313a;
    color: #b0bec5;
    padding: 6px;
    border: none;
    border-right: 1px solid #3f3f4a;
    border-bottom: 1px solid #3f3f4a;
    font-weight: bold;
}

QProgressBar {
    border: 1px solid #3f3f4a;
    border-radius: 4px;
    text-align: center;
    background-color: #2a2a32;
}

QProgressBar::chunk {
    background-color: #00bfa5;
    border-radius: 3px;
}

QTabWidget::pane {
    border: 1px solid #3f3f4a;
    border-radius: 6px;
    background-color: #2a2a32;
}

QTabBar::tab {
    background-color: #31313a;
    color: #b0bec5;
    padding: 8px 20px;
    border-top-left-radius: 4px;
    border-top-right-radius: 4px;
    margin-right: 2px;
}

QTabBar::tab:selected {
    background-color: #2a2a32;
    color: white;
    border-bottom: 2px solid #7c4dff;
}

QScrollBar:vertical {
    background: #1e1e24;
    width: 12px;
    margin: 0px 0px 0px 0px;
}

QScrollBar::handle:vertical {
    background: #3f3f4a;
    min-height: 20px;
    border-radius: 6px;
    margin: 2px;
}

QScrollBar::handle:vertical:hover {
    background: #50505c;
}
)";

#endif // STYLESHEET_H
