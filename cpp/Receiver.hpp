#pragma once

#include "Acknowledgement.hpp"
#include "Packet.hpp"

class Receiver {

private:
    int receivedPackets;

public:
    Receiver() {
        receivedPackets = 0;
    }

    Acknowledgement receivePacket(const Packet& packet) {

        receivedPackets++;

        return Acknowledgement(
                packet.getPacketId()
        );
    }

    int getReceivedPackets() const {
        return receivedPackets;
    }
};
