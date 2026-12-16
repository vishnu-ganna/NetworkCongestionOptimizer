#pragma once

class Acknowledgement {

private:
    int packetId;

public:
    explicit Acknowledgement(int packetId) {
        this->packetId = packetId;
    }

    int getPacketId() const {
        return packetId;
    }
};
