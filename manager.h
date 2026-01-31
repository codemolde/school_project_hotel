#ifndef MANAGER_H
#define MANAGER_H

#include <QVector>
#include <QString>
#include "room.h"

class HotelManager {
public:
    QVector<Room> rooms;

    void loadRooms();
    void saveRooms();
    bool bookRoom(int index, const QString& firstName, const QString& lastName, const QString& mobile);
    bool checkoutRoom(int index);

private:
    void generateDefaultRooms();
    QString dataFilePath();
};

#endif
