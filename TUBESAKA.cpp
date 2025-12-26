#include <iostream>
#include <vector>
#include <chrono>   
#include <iomanip>  

using namespace std;
using namespace std::chrono;

int fibonacciRecursive(int n) {
    if (n <= 1)
        return n;
    return fibonacciRecursive(n - 1) + fibonacciRecursive(n - 2);
}
int fibonacciIterative(int n) {
    if (n <= 1)
        return n;
    
    int a = 0;
    int b = 1;
    int c;
    
    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

void runBenchmark() {
    vector<int> inputs;
    int inputN;

    cout << "\n=== MODE INPUT MANUAL ===\n";
    cout << "Masukkan angka N, lalu tekan Enter.\n";
    cout << "Masukkan angka 0 untuk berhenti input dan mulai analisis.\n";
    cout << "-----------------------------------------------------\n";
    cout << "Masukkan N: ";
    cin >> inputN;
    while (inputN != 0) {
        inputs.push_back(inputN);
        cout << "Masukkan N: ";
        cin >> inputN;
    }
    if (inputs.empty()) {
        cout << "Tidak ada data.\n";
        return;
    }
    cout << "\n=== HASIL ANALISIS ===\n";
    cout << "Satuan Waktu: Nanoseconds (ns)\n"; 
    cout << "1 us (mikro) = 1.000 ns (nano)\n\n";
    cout << left << setw(10) << "Input (N)" 
         << setw(20) << "Hasil" 
         << setw(25) << "Waktu Iteratif (ns)" 
         << setw(25) << "Waktu Rekursif (ns)" << endl;
    cout << string(80, '-') << endl;
    for (size_t i = 0; i < inputs.size(); i++) {
        int n = inputs[i];
        int hasil = 0;
        high_resolution_clock::time_point startIter = high_resolution_clock::now();
        hasil = fibonacciIterative(n);
        high_resolution_clock::time_point stopIter = high_resolution_clock::now();
      
        nanoseconds durationIter = duration_cast<nanoseconds>(stopIter - startIter);

        high_resolution_clock::time_point startRec = high_resolution_clock::now();
        fibonacciRecursive(n); 
        high_resolution_clock::time_point stopRec = high_resolution_clock::now();
        
        nanoseconds durationRec = duration_cast<nanoseconds>(stopRec - startRec);

        cout << left << setw(10) << n 
             << setw(20) << hasil 
             << setw(25) << durationIter.count() 
             << setw(25) << durationRec.count() << endl;
    }
    cout << string(80, '-') << endl;
}

int main() {
    int pilihan = 0;
    int n;

    while (pilihan != 3) {
        cout << "\n=== MENU ===\n";
        cout << "1. Hitung satu nilai\n";
        cout << "2. Analisis (Input Manual)\n";
        cout << "3. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                cout << "Masukkan N: ";
                cin >> n;
                cout << "Hasil: " << fibonacciIterative(n) << endl;
                break;
            case 2:
                runBenchmark();
                break;
            case 3:
                cout << "Program selesai.\n";
                break;
            default:
                cout << "Pilihan salah.\n";
        }
    }

    return 0;
}
