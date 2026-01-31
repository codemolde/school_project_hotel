#ifndef ROOM_H
#define ROOM_H

#include <QString>

struct Room {
    int number;
    QString type;
    double price;
    bool booked;
    QString firstName;
    QString lastName;
    QString mobile;
};

#endif
