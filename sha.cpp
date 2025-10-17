#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
using namespace std;

#define ROTRIGHT(word, bits) (((word) >> (bits)) | ((word) << (32-(bits))))
unsigned int K[64] = {
  0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
  0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
  0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
  0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
  0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
  0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
  0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
  0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befff9,0xa4506ceb,0xbef9a3f7,0xc67178f2
};

unsigned int Ch(unsigned int x, unsigned int y, unsigned int z) { return (x & y) ^ (~x & z); }
unsigned int Maj(unsigned int x, unsigned int y, unsigned int z) { return (x & y) ^ (x & z) ^ (y & z); }
unsigned int Sig0(unsigned int x) { return ROTRIGHT(x,2) ^ ROTRIGHT(x,13) ^ ROTRIGHT(x,22); }
unsigned int Sig1(unsigned int x) { return ROTRIGHT(x,6) ^ ROTRIGHT(x,11) ^ ROTRIGHT(x,25); }
unsigned int sig0(unsigned int x) { return ROTRIGHT(x,7) ^ ROTRIGHT(x,18) ^ (x >> 3); }
unsigned int sig1(unsigned int x) { return ROTRIGHT(x,17) ^ ROTRIGHT(x,19) ^ (x >> 10); }

string toHex(unsigned int x) {
    stringstream ss;
    ss << hex << setw(8) << setfill('0') << x;
    return ss.str();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Please provide file name\n";
        return 0;
    }

    ifstream file(argv[1], ios::binary);
    if (!file.is_open()) {
        cout << "Cannot open file!\n";
        return 0;
    }

    vector<unsigned char> data((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();

unsigned int h0=0x6a09e667, h1=0xbb67ae85, h2=0x3c6ef372, h3=0xa54ff53a;
unsigned int h4=0x510e527f, h5=0x9b05688c, h6=0x1f83d9ab, h7=0x5be0cd19;
unsigned long long bitlen = data.size() * 8;
    data.push_back(0x80);
    while ((data.size() % 64) != 56) data.push_back(0x00);

    for (int i = 7; i >= 0; i--) data.push_back((bitlen >> (i * 8)) & 0xff);

    for (size_t chunk = 0; chunk < data.size(); chunk += 64) {
        unsigned int w[64];
        for (int i = 0; i < 16; i++) {
            w[i] = (data[chunk + i*4] << 24) | (data[chunk + i*4 + 1] << 16)
                 | (data[chunk + i*4 + 2] << 8) | (data[chunk + i*4 + 3]);
        }
        for (int i = 16; i < 64; i++) {
            w[i] = sig1(w[i-2]) + w[i-7] + sig0(w[i-15]) + w[i-16];
        }

        unsigned int a=h0, b=h1, c=h2, d=h3, e=h4, f=h5, g=h6, h=h7;
        for (int i = 0; i < 64; i++) {
            unsigned int temp1 = h + Sig1(e) + Ch(e,f,g) + K[i] + w[i];
            unsigned int temp2 = Sig0(a) + Maj(a,b,c);
            h = g;
            g = f;
            f = e;
            e = d + temp1;
            d = c;
            c = b;
            b = a;
            a = temp1 + temp2;
        }

        h0 += a; h1 += b; h2 += c; h3 += d;
        h4 += e; h5 += f; h6 += g; h7 += h;
    }

    string result = toHex(h0) + toHex(h1) + toHex(h2) + toHex(h3) +
                    toHex(h4) + toHex(h5) + toHex(h6) + toHex(h7);

    cout << "SHA256 hash is:\n" << result << endl;
    int i = 0; 
    i = i + 1;
    return 0;
}
