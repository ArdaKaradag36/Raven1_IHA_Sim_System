#undef main
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "../common/protocol.h"
#include "../common/sqlite3.h" // Veritabanı kütüphanemiz

#pragma comment(lib, "ws2_32.lib")

// Renk kodları
#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define CYAN    "\033[1;36m"

int main() {
    // 1. Veritabanını Hazırla
    sqlite3* db;
    if (sqlite3_open("raven1_flight_logs.db", &db)) {
        std::cerr << "Veritabani acilamadi!" << std::endl;
        return 1;
    }

    // Tabloyu oluştur (id, zaman, irtifa, hiz, batarya)
    const char* createTableSql = "CREATE TABLE IF NOT EXISTS FlightLogs ("
                                 "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
                                 "PacketID INT,"
                                 "Timestamp DATETIME,"
                                 "Altitude FLOAT,"
                                 "Speed FLOAT,"
                                 "Battery INT);";
    sqlite3_exec(db, createTableSql, 0, 0, 0);

    // 2. Network Hazırlığı
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    SOCKET recvSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    
    sockaddr_in recvAddr;
    recvAddr.sin_family = AF_INET;
    recvAddr.sin_port = htons(12345);
    recvAddr.sin_addr.s_addr = INADDR_ANY;
    bind(recvSocket, (sockaddr*)&recvAddr, sizeof(recvAddr));

    IhaDataPacket packet;
    sockaddr_in senderAddr;
    int addrLen = sizeof(senderAddr);

    std::cout << CYAN << "Raven-1 Yer Kontrol ve Kayit Merkezi Aktif..." << RESET << std::endl;

    while (true) {
        int bytesReceived = recvfrom(recvSocket, reinterpret_cast<char*>(&packet), sizeof(IhaDataPacket), 
                                     0, (sockaddr*)&senderAddr, &addrLen);

        if (bytesReceived > 0 && packet.checksum == calculateChecksum(packet)) {
            // Ekrana basma
            std::cout << GREEN << "[KAYIT] ID: " << packet.packetId << " Alindi." << RESET << std::endl;

            // 3. Veritabanına Yazma (SQL INSERT)
            std::string insertSql = "INSERT INTO FlightLogs (PacketID, Timestamp, Altitude, Speed, Battery) VALUES (" +
                                    std::to_string(packet.packetId) + ", " +
                                    "datetime(" + std::to_string(packet.timestamp) + ", 'unixepoch'), " +
                                    std::to_string(packet.altitude) + ", " +
                                    std::to_string(packet.speed) + ", " +
                                    std::to_string(packet.battery) + ");";
            
            sqlite3_exec(db, insertSql.c_str(), 0, 0, 0);
        }
    }

    sqlite3_close(db);
    return 0;
}