//Omar Mohamed Bahgat-20245037-Youssef Mahmoud Medhat-20246137-G4-RSA_CryptoAssignment5
#include<iostream>
#include<algorithm>
using namespace std;

bool is_prime(int x) {
    if (x<=1)return false;
    if (x<=3) return true;

    //factor bta3 ay rakm wahed fihom <=x^(0.5) the other one >=(x^0.5) fa stopping function i*i<=x
    for (int i=2;i*i<=x;i++) {
        if (x%i==0)return false;
    }
    return true;
}

/* 3amlha b-eclluidian method gcd(x,y)->gcd(x,y mod x)->gcd(r5,0)=r5
 * lw tel3 x>y fa hatzbot mn tany iteration*/
int gcd(int x, int y) {
        while (y != 0) {
            int temp = y;
            y = x % y;
            x = temp;
        }
    return x;
}

//data types are long 3shan al RSA shaghal dwl"ty 2048 bit aw aktr
long long int square_and_multiply(long long int base,long long int power,long long int mod) {
    long long result=1; //3shan 1 dah neutral multiplication value

    while (power>0) {
        if (power%2==1) {   //lw bit "lii 3la ymiin b wahed
            result=(result*base)%mod;
        }

        base=(base*base)%mod;  //square step dih ll zero w one
        power/=2;
    }
    return result;
}

int extendedGCD(int a, int b, int &x, int &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int g = extendedGCD(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a/b) * y1;
    return g;
}

int modInverse(int e, int phi) {
    int x, y;
    int g = extendedGCD(e, phi, x, y);
    if (g != 1) return -1; // no inverse
    return (x % phi + phi) % phi;
}


int main() {
    int p, q;

    do {
        cout<<"Enter prime p: ";
        cin>>p;
    } while (!is_prime(p));

    do {
        cout<<"Enter prime q: ";
        cin>>q;
    } while (!is_prime(q));

    int n=p*q;
    int phi=(p-1)*(q-1);

    int e;
    while (true) {

        cout<<"Enter e (must be coprime with phi) and bigger than 0: ";
        cin>>e;

        if (gcd(e,phi)==1 && e>=1 && e<phi) {
            break;
        } else {
            cout << "Invalid answer Try again.\n";
        }
    }

    int d = modInverse(e, phi);

    int message;
    cout << "Enter plaintext (number < n): ";
    cin >> message;


    long long cipher = square_and_multiply(message, e, n);


    long long decrypted = square_and_multiply(cipher, d, n);


    cout << "p=" << p <<",q="<<q<<endl;
    cout << "n=" << n <<endl;
    cout << "phi(n)="<<phi<<endl;

    cout << "\nPublic Key (e,n):("<<e<<", "<<n<<")"<<endl;
    cout << "Private Key (d,n):("<<d<<","<<n<<")"<<endl;

    cout << "Plaintext: "<<message<<endl;
    cout << "Ciphertext: "<<cipher<<endl;
    cout << "Decrypted: "<<decrypted<<endl;

    return 0;
}