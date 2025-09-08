#ifndef LIBRARIES_HPP
#define LIBRARIES_HPP
#pragma once

// Include std libraries



// Include Qt libraries
#include <QtCore/QParallelAnimationGroup>
#include <QtCore/QPropertyAnimation>
#include <QtCore/QXmlStreamReader>
#include <QtCore/QMimeData>
#include <QtCore/QSettings>
#include <QtCore/QDebug>
#include <QtCore/QEvent>
#include <QtCore/QDir>

#include <QtGui/QDragEnterEvent>
#include <QtGui/QStaticText>
#include <QtGui/QHelpEvent>
#include <QtGui/QPainter>
#include <QtGui/QDrag>

#include <QtWebEngineWidgets/QWebEngineSettings>
#include <QtWebEngineWidgets/QWebEngineView>

#include <QtWidgets/QStyledItemDelegate>
#include <QtWidgets/QStackedLayout>
#include <QtWidgets/QApplication>
#include <QtWidgets/QColorDialog>
#include <QtWidgets/QStyleOption>
#include <QtWidgets/QDockWidget>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QToolTip>
#include <QtWidgets/QWidget>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>

#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTableWidgetItem>
#include "QtWidgets/QButtonGroup"
#include <QtWidgets/QListWidget>
#include <QtWidgets/QListWidgetItem>


// Declare usings
using uint = unsigned int;


// Declare structs
struct Element {
    QString nameID;
    QString name;
    QString description;
};


// Declare enums
enum class Theme {
    DARK,
    LIGHT
};

enum class ElementType {
    NONE,
    PARAGRAPH,
    TITLE,
    INPUT,
    IMAGE,
    VIDEO,
    AUDIO,
    TABLE,
    CALENDAR,
    GROUP
};


#endif
