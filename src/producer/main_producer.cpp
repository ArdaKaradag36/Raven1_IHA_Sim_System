#undef main
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <chrono>
#include <ctime> // Zaman fonksiyonu için gerekli
#include "../common/protocol.h"

#pragma comment(lib, "ws2_32.lib")

int main() {
    // 1. Windows Socket Hazırlığı
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET sendSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sockaddr_in receiverAddr;
    receiverAddr.sin_family = AF_INET;
    receiverAddr.sin_port = htons(12345);
    inet_pton(AF_INET, "127.0.0.1", &receiverAddr.sin_addr);

    IhaDataPacket currentPacket;
    currentPacket.packetId = 0;
    
    std::cout << "Raven-1 IHA Yayina Basliyor..." << std::endl;

    // 2. Simülasyon Döngüsü
    while (true) {
        currentPacket.packetId++;
        currentPacket.altitude = 100.0f + (rand() % 50);
        currentPacket.speed = 60.0f + (rand() % 10);
        currentPacket.battery = 100 - (currentPacket.packetId / 10 % 100);
        currentPacket.airQuality = 20.0f + (rand() % 30);

        // --- YENİ: ZAMAN DAMGASI EKLEME ---
        // Paketin gönderildiği o anki sistem saatini (saniye cinsinden) ekliyoruz
        currentPacket.timestamp = std::time(nullptr); 

        // Zaman bilgisini de içerecek şekilde Checksum hesaplıyoruz
        currentPacket.checksum = calculateChecksum(currentPacket);

        // 3. Paketi Binary Olarak Gönder
        sendto(sendSocket, reinterpret_cast<const char*>(&currentPacket), sizeof(IhaDataPacket), 
               0, (sockaddr*)&receiverAddr, sizeof(receiverAddr));

        // Terminal çıktısını da güncelleyelim
        std::cout << "[Paket #" << currentPacket.packetId << "] Veri Gonderildi. (Saat: " 
                  << currentPacket.timestamp << ")" << std::endl;

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    closesocket(sendSocket);
    WSACleanup();
    return 0;
}