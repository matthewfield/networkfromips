#include <bitset>
#include <cstring>
#include <iostream>
#include <sstream>
#include <vector>

typedef std::vector<int> ipvect;

void invalidIP(int ipno) {
    std::printf("Input error, IP address %d not valid\n", ipno);
    std::exit(-1);
}

void invalidIP(char *ip) {
    std::printf("Input error, IP address %s not valid\n", ip);
    std::exit(-1);
}

ipvect ipToOctets(char *ip, int ipno) {
    std::string octet_s;
    int octet_i;
    std::vector<int> octets;
    std::string ipstring;

    ipstring.assign(ip, ip + std::strlen(ip));
    std::stringstream ss(ipstring);

    while (std::getline(ss, octet_s, '.')) {
        try {
            octet_i = std::stoi(octet_s);
        } catch (...) {
            invalidIP(ipno);
        }
        if (octet_i < 0 || octet_i > 254) {
            invalidIP(ip);
        }
        octets.push_back(octet_i);
    }
    if (octets.size() < 4 || octets[0] == 0) {
        invalidIP(ip);
    }
    return octets;
}

void printOctetsBinary(ipvect ip) {
    std::cout << std::bitset<8>(ip[0]) << " " << std::bitset<8>(ip[1]) << " "
              << std::bitset<8>(ip[2]) << " " << std::bitset<8>(ip[3])
              << std::endl;
}

std::bitset<32> concatOctets(const std::bitset<8> &b1, const std::bitset<8> &b2,
                             const std::bitset<8> &b3,
                             const std::bitset<8> &b4) {
    std::string s1 = b1.to_string();
    std::string s2 = b2.to_string();
    std::string s3 = b3.to_string();
    std::string s4 = b4.to_string();
    return std::bitset<32>(s1 + s2 + s3 + s4);
}

void printAddrBinary(ipvect ip) {
    std::bitset<32> fullip =
        concatOctets(std::bitset<8>(ip[0]), std::bitset<8>(ip[1]),
                     std::bitset<8>(ip[2]), std::bitset<8>(ip[3]));
    std::cout << fullip << std::endl;
}

ipvect findMask(ipvect ip1, ipvect ip2) {
    ipvect mask;
    bool matching = true;
    for (int i = 0; i < 4; i++) {
        std::bitset<8> b1(ip1[i]);
        std::bitset<8> b2(ip2[i]);
        std::bitset<8> mask_octet;
        for (int b = 7; b > -1; b--) {
            if (b1[b] != b2[b]) {
                matching = false;
            }
            mask_octet[b] = matching ? 1 : 0;
        }
        mask.push_back(mask_octet.to_ulong());
    }
    return mask;
}

int getMaskBits(ipvect mask) {
    std::bitset<32> fullmask =
        concatOctets(std::bitset<8>(mask[0]), std::bitset<8>(mask[1]),
                     std::bitset<8>(mask[2]), std::bitset<8>(mask[3]));

    int maskbits;
    for (int i = 0; i < 32; i++) {
        maskbits = i;
        if (fullmask[i] != 0) {
            break;
        }
    }
    return 32 - maskbits;
}

ipvect findNetwork(ipvect ip, ipvect mask) {
    ipvect network;
    for (int o = 0; o < 4; o++) {
        std::bitset<8> b1(ip[o]);
        std::bitset<8> b2(mask[o]);
        std::bitset<8> netoct;
        for (int b = 0; b < 8; b++) {
            netoct[b] = (int)b1[b] & (int)b2[b];
        }
        network.push_back(netoct.to_ulong());
    }
    return network;
}

int main(int argc, char *argv[]) {

    if (argc < 2 || argv[1] == NULL || argv[2] == NULL) {
        std::printf("Input error, need at least two IP addresses\n");
        exit(-1);
    }

    ipvect ip1 = ipToOctets(argv[1], 1);
    ipvect ip2 = ipToOctets(argv[2], 2);

    // printOctetsBinary(ip1);
    // printOctetsBinary(ip2);

    ipvect mask = findMask(ip1, ip2);
    // printOctetsBinary(mask);
    int maskbits = getMaskBits(mask);
    ipvect network = findNetwork(ip1, mask);
    std::cout << network[0] << "." << network[1] << "." << network[2] << "."
              << network[3] << "/" << maskbits << std::endl;
}
