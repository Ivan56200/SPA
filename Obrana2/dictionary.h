#ifndef DICTIONARY_H
#define DICTIONARY_H

typedef struct Word {
	char *word; // rijec
	int count; // broj pojavljivanja rijeci
	struct Word *next; 
} Word;

typedef Word* Dictionary;

// kreaira novi prazni rjecnik
Dictionary create();

// dodaje rijec ili uvecava broj pojavljivanja rijeci u rjecniku
// rijeci se dodaju u abecednom redu
void add(Dictionary dict, char *str);

// ispisuje sve rijeci i broj pojavljivanja svake rijeci
void print(Dictionary dict);

// bri�e cijeli rje�nik
void destroy(Dictionary dict);

//////////////////////////////////////////////////

int filter(Word* w);

void filterDictionary(Dictionary dict, int (*filter)(Word *w));

void splitDictionary(Dictionary dict, Dictionary *a, Dictionary *b, int (*split)(Word *w));

Dictionary copyDictionary(Dictionary dict);

void shuffleDictionary(Dictionary dict);




//==================================================
// DODAJ ELEMENT NA "X" MJESTO
//==================================================

//na predzanje mjesto dodaj 2 elementa
void dodajPredzadnje(Dictionary dict, char* str);


void dodajXprijeT(Dictionary dict, char* str);

//Dodaj element na prvo mjesto
void dodajNaPrvo(Dictionary dict, char* str);

//Dodaj element na drugo mjesto
void dodajNaDrugo(Dictionary dict, char* str);

//Dodaj element na deseto mjesto
void dodajNaDeseto(Dictionary dict, char* str);

//Dodaj element na zadnje mjesto
void dodajNaZadnje(Dictionary dict, char* str);

void dodajPetPrijeKraja(Dictionary dict, char* str);

void dodajXNaPocetak(Dictionary dict);





//==================================================
// ZAMJENI X i Y ELEMENTE
//==================================================

void zamjeniZadnjiIPredzanji(Dictionary dict);

void zadnjiNaPrvo(Dictionary dict);





//==================================================
// OBRISI ELEMENTE
//==================================================

//Izbrisi zadnja 2 elementa
void izbrisiZadnja2(Dictionary dict);

//Obrisat drugi i treci element
void obrisiDrTr(Dictionary dict);

//Obrisat listu s najvise ponavljanja
void obrisiSNajPonavljanja(Dictionary dict);

//Obrisat najdulju listu
void obrisiNajduzu(Dictionary dict);





#endif

