#include "manager.h"
#include <QFile>
#include <QTextStream>
#include <QDir>

QString HotelManager::dataFilePath() {
    return "data/rooms.txt";
}

void HotelManager::generateDefaultRooms() {
    rooms.clear();
    rooms.append({101, "Single", 2000.0, false, "", "", ""});
    rooms.append({102, "Single", 2000.0, false, "", "", ""});
    rooms.append({201, "Double", 4000.0, false, "", "", ""});
    rooms.append({202, "Double", 4000.0, false, "", "", ""});
    rooms.append({301, "Double", 4500.0, false, "", "", ""});
    rooms.append({302, "Deluxe", 6500.0, false, "", "", ""});
    rooms.append({401, "Deluxe", 6500.0, false, "", "", ""});
    rooms.append({402, "Deluxe (With Balcony)", 8000.0, false, "", "", ""});
}

void HotelManager::loadRooms() {
    QDir dir;
    dir.mkpath("data");

    QFile file(dataFilePath());
    if (!file.exists() || file.size() == 0) {
        generateDefaultRooms();
        saveRooms();
        return;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        generateDefaultRooms();
        return;
    }

    rooms.clear();
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts = line.split("|");
        if (parts.size() < 7) continue;

        Room room;
        room.number = parts[0].toInt();
        room.type = parts[1];
        room.price = parts[2].toDouble();
        room.booked = (parts[3].toInt() == 1);
        room.firstName = parts[4];
        room.lastName = parts[5];
        room.mobile = parts[6];
        rooms.append(room);
    }
    file.close();

    if (rooms.isEmpty()) {
        generateDefaultRooms();
        saveRooms();
    }
}

void HotelManager::saveRooms() {
    QDir dir;
    dir.mkpath("data");

    QFile file(dataFilePath());
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return;
    }

    QTextStream out(&file);
    for (const Room& room : rooms) {
        out << room.number << "|"
            << room.type << "|"
            << room.price << "|"
            << (room.booked ? 1 : 0) << "|"
            << room.firstName << "|"
            << room.lastName << "|"
            << room.mobile << "\n";
    }
    file.close();
}

bool HotelManager::bookRoom(int index, const QString& firstName, const QString& lastName, const QString& mobile) {
    if (index < 0 || index >= rooms.size()) {
        return false;
    }
    if (rooms[index].booked) {
        return false;
    }
    rooms[index].booked = true;
    rooms[index].firstName = firstName;
    rooms[index].lastName = lastName;
    rooms[index].mobile = mobile;
    return true;
}

bool HotelManager::checkoutRoom(int index) {
    if (index < 0 || index >= rooms.size()) {
        return false;
    }
    if (!rooms[index].booked) {
        return false;
    }
    rooms[index].booked = false;
    rooms[index].firstName = "";
    rooms[index].lastName = "";
    rooms[index].mobile = "";
    return true;
}
