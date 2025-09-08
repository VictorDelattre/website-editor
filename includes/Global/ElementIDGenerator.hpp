#ifndef ELEMENTIDGENERATOR_HPP
#define ELEMENTIDGENERATOR_HPP
#pragma once

#include "libraries.hpp"

class ElementIDGenerator
{
public:
    static ElementIDGenerator& instance();

    QString generateUniqueID();
    void deleteID(QString const&);

private:
    ElementIDGenerator();
    ElementIDGenerator(ElementIDGenerator const&) = delete;
    ElementIDGenerator(ElementIDGenerator &&) = delete;
    ElementIDGenerator & operator=(ElementIDGenerator const&) = delete;
    ElementIDGenerator & operator=(ElementIDGenerator &&) = delete;
    ~ElementIDGenerator();

    QSettings _settings;
    uint _counter;
    QSet<uint> _deletedIDs;

};

#endif
