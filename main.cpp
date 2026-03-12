#include <iostream>
#include <bitset>
#include <vector>
#include <cstdint>
#include <algorithm>

using namespace std;

uint8_t generar_byte(bitset<93>& A, bitset<84>& B, bitset<111>& C);

int main() {

    //Inicializando Key y IV
    vector<uint8_t> key = {'H','e','l','l','o','W','o','r','l','d'};
    vector<uint8_t> IV  = {'H','e','l','l','o','W','o','r','l','d'};

    // Creando los 3 registros:
    bitset<93> A; // Registro A de 93 bits
    bitset<84> B; //Registro de 84 bits
    bitset<111> C; //Registro de 111 bits

    // Inicializando los registros con la clave y el IV:

    for(int i = 0; i < 80; i++){
        A[i] = (IV[i/8] >> (i%8)) & 1;
    }

    for(int i = 0; i < 80; i++){
        B[i] = (key[i/8] >> (i%8)) & 1;
    }

    C[110] = 1; // Los últimos tres bits del registro C se establecen en 1
    C[109] = 1;
    C[108] = 1;

    //Mostrar el estado inicial de los registros
    cout << "Estado inicial del registro A: " << A << endl;
    cout << "Estado inicial del registro B: " << B << endl;
    cout << "Estado inicial del registro C: " << C << endl;
    cout << "---------------------------------------------" << endl;

    //Implemantando la Wharm Up Fase de 1152 ciclos
    for(int i = 0; i < 1152; i++){

        int t1 = A[65] ^ A[92];
        int t2 = B[68] ^ B[83];
        int t3 = C[65] ^ C[110];

        t1 = t1 ^ (A[90] & A[91]) ^ B[77];
        t2 = t2 ^ (B[81] & B[82]) ^ C[86];
        t3 = t3 ^ (C[108] & C[109]) ^ A[68];

        // shift registro A
        A = A << 1; // Shift left
        A[0] = t3;

        // shift registro B
        B = B << 1; // Shift left
        B[0] = t1;

        // shift registro C
        C = C << 1; // Shift left
        C[0] = t2;
    }

    //Mostrar el estado despues de Warn Up de los registros
    cout << "Estado  del registro A: " << A << endl;
    cout << "Estado  del registro B: " << B << endl;
    cout << "Estado  del registro C: " << C << endl;
    cout << "---------------------------------------------" << endl;


    //Mensaje a encriptar
    string mensaje = "Ojala se te acabe la mirada constante la palabra precisa la sonrisa perfecta";
    cout<<"Mensaje original: " << mensaje << endl;
    vector<uint8_t> mensajeBytes(mensaje.begin(), mensaje.end());
    vector<uint8_t> ciphertext;

    //Guardar estado de los registros antes de encriptar
    bitset<93> A_init = A;
    bitset<84> B_init = B;
    bitset<111> C_init = C;

    for(int i = 0; i < mensajeBytes.size(); i++){
        uint8_t ks = generar_byte(A,B,C);
        uint8_t c = mensajeBytes[i] ^ ks;
        ciphertext.push_back(c);
    }

    cout<<"----------------------------------------------" << endl;
    cout<<"Mensaje encriptado: ";
    for(auto c : ciphertext)
        printf("%02X ", c);

    cout<<endl;


    //Cargar el estado de los registros antes de encriptar
    A = A_init;
    B = B_init; 
    C = C_init;

    // Desencriptar el mensaje
    vector<uint8_t> decryptedMessage;
    for(int i = 0; i < ciphertext.size(); i++){
        uint8_t ks = generar_byte(A,B,C);
        uint8_t m = ciphertext[i] ^ ks;
        decryptedMessage.push_back(m);
    }

    cout<<"----------------------------------------------" << endl;
    cout<<"Mensaje desencriptado: " << string(decryptedMessage.begin(), decryptedMessage.end()) << endl;


    return 0;
}

uint8_t generar_byte(bitset<93>& A, bitset<84>& B, bitset<111>& C){

    uint8_t byte = 0;

    for(int i = 0; i < 8; i++){

        int t1 = A[65] ^ A[92];
        int t2 = B[68] ^ B[83];
        int t3 = C[65] ^ C[110];

        int z = t1 ^ t2 ^ t3;

        byte |= (z << i);

        t1 ^= (A[90] & A[91]) ^ B[77];
        t2 ^= (B[81] & B[82]) ^ C[86];
        t3 ^= (C[108] & C[109]) ^ A[68];

        A <<= 1;
        A[0] = t3;

        B <<= 1;
        B[0] = t1;

        C <<= 1;
        C[0] = t2;
    }

    return byte;
}

