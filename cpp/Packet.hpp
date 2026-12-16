#pragma once

class Packet {

private:
    int packetId;

public:
    explicit Packet(int packetId) {
        this->packetId = packetId;
    }

    int getPacketId() const {
        return packetId;
    }
};
