#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <cstdint>
#include <ctime> // Zaman fonksiyonları için

#pragma pack(push, 1) 
struct IhaDataPacket {
    uint32_t packetId;
    float altitude;
    float speed;
    uint8_t battery;
    float airQuality;
    time_t timestamp;      // <--- Yeni: Gönderildiği anın zamanı
    uint16_t checksum;
};
#pragma pack(pop)

inline uint16_t calculateChecksum(const IhaDataPacket& data) {
    uint16_t sum = 0;
    const uint8_t* ptr = reinterpret_cast<const uint8_t*>(&data);
    for (size_t i = 0; i < sizeof(IhaDataPacket) - 2; ++i) {
        sum += ptr[i];
    }
    return sum;
}

#endif