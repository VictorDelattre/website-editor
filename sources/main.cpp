#include "libraries.hpp"

#include "MainWindow.hpp"

#include "Global/CustomStyle.hpp"

#include <QTranslator>
#include <QLibraryInfo>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    QApplication qApplication(argc, argv);

//    // Charger la traduction pour Qt
//    QTranslator qtTranslator;
//    qtTranslator.load("qt_" + QLocale::system().name(), QLibraryInfo::location(QLibraryInfo::TranslationsPath));
//    qApplication.installTranslator(&qtTranslator);

//    // Charger la traduction pour l'application
//    QTranslator appTranslator;
//    appTranslator.load("Projet_" + QLocale::system().name(), ":/translations");
//    qApplication.installTranslator(&appTranslator);

    // Load the application translation
    QTranslator translator;
    if (translator.load(":/translations/fr_FR.qm")) QCoreApplication::installTranslator(&translator);

    QCoreApplication::setOrganizationName("Stage2023");
    QCoreApplication::setApplicationName("Website Editor");

    CustomStyle *customStyle(new CustomStyle(QStyleFactory::create("Fusion")));


    MainWindow mainWindow(customStyle);
    mainWindow.show();

    int result(qApplication.exec());

    return result;
}
