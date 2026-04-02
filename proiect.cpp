#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <fstream>
#include <string>
#include <utility>

using namespace std;

void copiazaArray(int sursa[], int destinatie[], int n) {
    for (int i = 0; i < n; i++) {
        destinatie[i] = sursa[i];
    }
}

string NumeTip(int tip) {
    if (tip == 1) return "Aleator";
    if (tip == 2) return "Sortat";
    if (tip == 3) return "Invers Sortat";
    if (tip == 4) return "Aproape Sortat";
    if (tip == 5) return "Plata (multe duplicate)";
    return "Necunoscut";
}

void afiseazaTimpFormatat(string numeAlgoritm, double timpNano) {
    cout << "  " << numeAlgoritm << ": ";

    if (timpNano < 1000.0) {
        cout << timpNano << " nanosecunde\n";
    }
    else if (timpNano < 1000000.0) {
        cout << (timpNano / 1000.0) << " microsecunde\n";
    }
    else if (timpNano < 1000000000.0) {
        cout << (timpNano / 1000000.0) << " milisecunde\n";
    }
    else {
        cout << (timpNano / 1000000000.0) << " secunde\n";
    }
}


void bubbleSort(int arr[], int n) {
    bool schimbat;
    for (int i = 0; i < n - 1; i++) {
        schimbat = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                schimbat = true;
            }
        }
        if (!schimbat) break;
    }
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int cheie = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > cheie) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = cheie;
    }
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int indexMinim = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[indexMinim]) indexMinim = j;
        }
        if (indexMinim != i) swap(arr[i], arr[indexMinim]);
    }
}

int partitionare(int arr[], int stanga, int dreapta) {
    int pivot = arr[dreapta];
    int i = (stanga - 1);
    for (int j = stanga; j <= dreapta - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[dreapta]);
    return (i + 1);
}

void quickSort_Recursiv(int arr[], int stanga, int dreapta) {
    if (stanga < dreapta) {
        int pi = partitionare(arr, stanga, dreapta);
        quickSort_Recursiv(arr, stanga, pi - 1);
        quickSort_Recursiv(arr, pi + 1, dreapta);
    }
}

void quickSort(int arr[], int n) {
    quickSort_Recursiv(arr, 0, n - 1);
}


void genereazaDate(int arr[], int n, int tip) {
    if (tip == 1) {
        for (int i = 0; i < n; i++) arr[i] = rand() % 100000;
    } else if (tip == 2) {
        for (int i = 0; i < n; i++) arr[i] = i;
    } else if (tip == 3) {
        for (int i = 0; i < n; i++) arr[i] = n - i;
    } else if (tip == 4) {
        for (int i = 0; i < n; i++) arr[i] = i;
        int stricate = n * 5 / 100;
        if (stricate == 0) stricate = 1;
        for (int i = 0; i < stricate; i++) swap(arr[rand() % n], arr[rand() % n]);
    } else if (tip == 5) {
        int valori[] = {10, 20, 30};
        for (int i = 0; i < n; i++) arr[i] = valori[rand() % 3];
    }
}

void salveazaNesortatTXT(ofstream& fisier, int arr[], int n, string numeTip) {
    fisier << "Marime: " << n << " | Tip: " << numeTip << "\nElemente: ";
    for (int i = 0; i < n; i++) fisier << arr[i] << " ";
    fisier << "\n\n";
}

void salveazaSortatCSV(ofstream& fisier, int arr[], int n, string numeTip) {
    fisier << n << "," << numeTip;
    for (int i = 0; i < n; i++) fisier << "," << arr[i];
    fisier << "\n";
}

double masoaraTimp(void (*functieSortare)(int[], int), int dateOriginale[], int n) {
    int repetari = 10;
    long long timpNano = 0;
    int* dateDeSortat = new int[n];

    while (true) {
        auto start = chrono::high_resolution_clock::now();

        for(int r = 0; r < repetari; r++) {
            copiazaArray(dateOriginale, dateDeSortat, n);
            functieSortare(dateDeSortat, n);
        }

        auto end = chrono::high_resolution_clock::now();
        timpNano = chrono::duration_cast<chrono::nanoseconds>(end - start).count();

        if (timpNano > 0) break;
        else repetari *= 10;
    }

    delete[] dateDeSortat;
    return (double)timpNano / repetari;
}

int main() {
    srand(time(0));

    ofstream fisierTXT("nesortate.txt");
    ofstream fisierCSV("sortate.csv");

    if (!fisierTXT.is_open() || !fisierCSV.is_open()) {
        cout << "Eroare: Nu s-au putut deschide fisierele pentru salvare!" << endl;
        return 1;
    }

    fisierCSV << "Marime_Lista, Tip_Date, Elemente...\n";

    int marimiListe[] = {10, 100, 1000, 10000};
    int numarMarimi = sizeof(marimiListe) / sizeof(marimiListe[0]);

    cout << " *METODE DE SORTARE* \n";

    for (int m = 0; m < numarMarimi; m++) {
        int n = marimiListe[m];
        int* dateOriginale = new int[n];
        int* datePentruCSV = new int[n];

        for (int tip = 1; tip <= 5; tip++) {
            string numeTip = NumeTip(tip);

            cout << "\nMarime: " << n << " | Tip date: " << numeTip << "\n";

            genereazaDate(dateOriginale, n, tip);
            salveazaNesortatTXT(fisierTXT, dateOriginale, n, numeTip);

            copiazaArray(dateOriginale, datePentruCSV, n);
            quickSort(datePentruCSV, n);
            salveazaSortatCSV(fisierCSV, datePentruCSV, n, numeTip);

            double timpBubble = masoaraTimp(bubbleSort, dateOriginale, n);
            afiseazaTimpFormatat("Bubble Sort   ", timpBubble);

            double timpInsertion = masoaraTimp(insertionSort, dateOriginale, n);
            afiseazaTimpFormatat("Insertion Sort", timpInsertion);

            double timpSelection = masoaraTimp(selectionSort, dateOriginale, n);
            afiseazaTimpFormatat("Selection Sort", timpSelection);

            double timpQuick = masoaraTimp(quickSort, dateOriginale, n);
            afiseazaTimpFormatat("Quick Sort    ", timpQuick);
        }
        delete[] dateOriginale;
        delete[] datePentruCSV;
    }

    fisierTXT.close();
    fisierCSV.close();

    return 0;
}
