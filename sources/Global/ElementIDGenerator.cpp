#include "Global/ElementIDGenerator.hpp"

ElementIDGenerator::ElementIDGenerator()
    : _counter(_settings.value("counter", 0).toUInt())
{
    QStringList deletedIDsStrList = _settings.value("deletedIDs").toStringList();
    for (auto const& idStr : deletedIDsStrList) {
        uint id = idStr.toUInt();
        _deletedIDs.insert(id);
    }
}

ElementIDGenerator::~ElementIDGenerator()
{
    _settings.setValue("counter", _counter);

    QStringList deletedIDsStrList;
    for (uint deletedID : _deletedIDs) {
        deletedIDsStrList.append(QString::number(deletedID));
    }
    _settings.setValue("deletedIDs", deletedIDsStrList);
}

ElementIDGenerator& ElementIDGenerator::instance()
{
    static ElementIDGenerator instance;
    return instance;
}

QString ElementIDGenerator::generateUniqueID()
{
    uint id;
    if (_deletedIDs.isEmpty()) {
        id = _counter;
        _counter++;
    } else {
        id = *_deletedIDs.begin();
        _deletedIDs.remove(id);
    }
    QString uniqueID = "element_" + QString::number(id);
    return uniqueID;
}

void ElementIDGenerator::deleteID(QString const& idToDelete)
{
    QString idStr = idToDelete.mid(QString("element_").length());
    uint id = idStr.toInt();
    _deletedIDs.insert(id);
}
