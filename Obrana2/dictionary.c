#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "dictionary.h"


Dictionary create(){
	Dictionary d;
	d = malloc(sizeof(Word));

	d->word = NULL;
	d->count = 0;
	d->next = NULL;

	return d;
}


void add(Dictionary dict, char *str){
	Word *p = dict;

	while(p->next != NULL && strcmp(p->next->word, str) < 0)
		p = p->next;

	if(p->next != NULL && strcmp(p->next->word, str) == 0){
		p->next->count++;
		return;
	}

	Word *n = malloc(sizeof(Word));
    n->word = malloc(strlen(str)+1);
	strcpy(n->word, str);

	n->count = 1;

	n->next = p->next;
	p->next = n;
}


void print(Dictionary dict){
	Word *p = dict->next;

	while(p != NULL){
		printf("%s %d\n", p->word, p->count);
		p = p->next;
	}
}


void destroy(Dictionary dict){
	Word *p = dict->next;

	while(p != NULL){
		Word *tmp = p;
		p = p->next;

		free(tmp->word);
		free(tmp);
	}
	free(dict);
}

int filter(Word *w){
	if(w->count >= 5 && w->count <= 10 &&
	   strlen(w->word) > 3)
		return 1;

	return 0;
}

void filterDictionary(Dictionary dict, int (*filter)(Word *w)){
	Word *p = dict;

	while(p->next != NULL){
		if(filter(p->next)){
			p = p->next;
		}
		else{
			Word *brisi = p->next;
			p->next = brisi->next;

			free(brisi->word);
			free(brisi);
		}
	}
}

void splitDictionary(Dictionary dict, Dictionary *a, Dictionary *b, int (*split)(Word *w)){
	*a = create();
	*b = create();

	Word *p = dict->next;

	while(p != NULL){
		Word *novi = malloc(sizeof(Word));

		novi->word = malloc(strlen(p->word)+1);
		strcpy(novi->word,p->word);

		novi->count = p->count;

		if(split(p)){ 
			novi->next = (*a)->next;
			(*a)->next = novi;
		}
		else{
			novi->next = (*b)->next;
			(*b)->next = novi;
		}

		p = p->next;
	}
}

Dictionary copyDictionary(Dictionary dict){
	Dictionary kopija = create();

	Word *p = dict->next;
	Word *zadnji = kopija;

	while(p != NULL){
		Word *novi = malloc(sizeof(Word));

		novi->word = malloc(strlen(p->word)+1);
		strcpy(novi->word,p->word);

		novi->count = p->count;
		novi->next = NULL;

		zadnji->next = novi;
		zadnji = novi;

		p = p->next;
	}
	return kopija;
}

void shuffleDictionary(Dictionary dict){
	int broj = 0;
	Word *p = dict->next;

	while(p != NULL){
		broj++;
		p = p->next;
	}

	if(broj < 2) return;

	Word **polje = malloc(broj * sizeof(Word *));
	p = dict->next;

	for(int i=0; i<broj; i++){
		polje[i] = p;
		p = p->next;
	}

	srand(time(NULL));

	for(int i=broj-1; i>0; i--){
		int j = rand() % (i+1);

		Word *tmp = polje[i];
		polje[i] = polje[j];
		polje[j] = tmp;
	}

	dict->next = polje[0];

	for(int i=0; i<broj-1; i++)
    	polje[i]->next = polje[i+1];

	polje[broj-1]->next = NULL;

	free(polje);
}


//==================================================
// OBRISI ELEMENTE
//==================================================

//Obrisi najduzu listu, tj. koja ima najvise slova
void obrisiNajduzu(Dictionary dict) {
	Word* p = dict->next;
	Word* prijasnji = dict;

	Word* najduza = p;
	Word* prijasnjaNajduza = dict;

	while (p != NULL) {
		if (strlen(najduza->word) < strlen(p->word)) {
			najduza = p;
			prijasnjaNajduza = prijasnji;
		}

		prijasnji = p;
		p = p->next;
	}

	prijasnjaNajduza->next = najduza->next;

	free(najduza->word);
	free(najduza);
}

//Obrisi listu koja ima najvise ponavljanja
void obrisiSNajPonavljanja(Dictionary dict) {
	Word* p = dict->next;
	Word* prethodni = dict;

	Word* max = p;
	Word* maxPrethodni = dict;

	while (p != NULL) {
		if (p->count > max->count) {
			max = p;
			maxPrethodni = prethodni;
		}

		prethodni = p;
		p = p->next;
	}

	maxPrethodni->next = max->next;

	free(max->word);
	free(max);
}


//obrisi 2. I 3. Element
void obrisiDrTr(Dictionary dict) {
	Word* p = dict->next;	//jer prvi element ostaje

	Word* brisi1 = p->next;
	Word* brisi2 = brisi1->next;

	p->next = brisi2->next;

	free(brisi1->word);
	free(brisi1);

	free(brisi2->word);
	free(brisi2);
}


//Izbrisi predzadnja 2 elementa
void izbrisiZadnja2(Dictionary dict) {
	int brojac = 0;
	Word* p = dict->next;

	while (p != NULL) {	//trazimo koliko ima elemenata
		brojac++;
		p = p->next;
	}

	p = dict;

	for (int i = 0; i < brojac - 2; i++) {
		p = p->next;
	}

	Word* obrisi = p->next;
	p->next = NULL;

	while (obrisi != NULL) {
		Word* tmp = obrisi;
		obrisi = obrisi->next;

		free(tmp->word);
		free(tmp);
	}
}





//==================================================
// ZAMJENI X i Y ELEMENTE
//==================================================

//Prebaci zadnji element na pocetak liste
void zadnjiNaPrvo(Dictionary dict) {
	Word* prijasnji = dict;
	Word* zadnji = dict->next;

	while (zadnji->next != NULL) {
		prijasnji = zadnji;
		zadnji = zadnji->next;
	}

	prijasnji->next = NULL;
	zadnji->next = dict->next;
	dict->next = zadnji;
}


//Prebaci zadnji element na predzadnje mjesto
void zamjeniZadnjiIPredzanji(Dictionary dict) {
	Word* prijasnji = dict;
	Word* predzadnji = dict->next;

	while (predzadnji->next->next != NULL) {
		prijasnji = prijasnji->next;
		predzadnji = predzadnji->next;
	}

	Word* zadnji = predzadnji->next;

	prijasnji->next = zadnji;
	zadnji->next = predzadnji;
	predzadnji->next = NULL;
}





//==================================================
// DODAJ ELEMENT NA "X" MJESTO
//==================================================

//Dodaj element na prvo mjesto
void dodajNaPrvo(Dictionary dict, char* str) {
	Word* novi = malloc(sizeof(Word));
	novi->word = malloc(strlen(str) + 1);
	strcpy(novi->word, str);
	novi->count = 1;

	novi->next = dict->next;
	dict->next = novi;
}


//Dodaj element na drugo mjesto
void dodajNaDrugo(Dictionary dict, char* str) {
	Word* p = dict->next;

	Word* novi = malloc(sizeof(Word));
	novi->word = malloc(strlen(str) + 1);
	strcpy(novi->word, str);
	novi->count = 1;

	novi->next = p->next;
	p->next = novi;
}


//Dodaj element na deseto mjesto
void dodajNaDeseto(Dictionary dict, char* str) {
	int brojac = 1;
	Word* p = dict->next;

	while (brojac != 9) {
		p = p->next;
		brojac++;
	}

	Word* novi = malloc(sizeof(Word));
	novi->word = malloc(strlen(str) + 1);
	strcpy(novi->word, str);
	novi->count = 1;

	novi->next = p->next;
	p->next = novi;

}


//Dodaj element na peto od kraja
void dodajPetPrijeKraja(Dictionary dict, char* str) {
	int brojac = 1;
	Word* p = dict->next;

	while (p->next != NULL) {
		p = p->next;
		brojac++;
	}

	Word* novi = malloc(sizeof(Word));
	novi->word = malloc(strlen(str) + 1);
	strcpy(novi->word, str);
	novi->count = 1;

	p = dict;
	for (int i = 0; i < brojac - 5; i++) {
		p = p->next;
	}

	novi->next = p->next;
	p->next = novi;
}


//Dodaj element na prezadnje mjesto
void dodajPredzadnje(Dictionary dict, char* str) {
	Word* p = dict;

	while (p->next->next != NULL) { //trazimo predzadnjeg
		p = p->next;
	}

	Word* novi = malloc(sizeof(Word)); //kreiramo novog
	novi->word = malloc(strlen(str) + 1);
	strcpy(novi->word, str);
	novi->count = 1;

	novi->next = p->next;	//umecemo ga
	p->next = novi;
}


//Dodaj element na zadnje mjesto
void dodajNaZadnje(Dictionary dict, char* str) {
	Word* p = dict->next;

	while (p->next != NULL) {
		p = p->next;
	}

	Word* novi = malloc(sizeof(Word));
	novi->word = malloc(strlen(str) + 1);
	strcpy(novi->word, str);
	novi->count = 1;

	novi->next = p->next;
	p->next = novi;
}


void dodajXprijeT(Dictionary dict, char* str) {
	Word* p = dict;

	while (p->next != NULL) {
		if (p->next->word[0] == 't')
			break;

		p = p->next;
	}

	Word* novi = malloc(sizeof(Word));
	novi->word = malloc(strlen(str) + 1);
	strcpy(novi->word, str);
	novi->count = 1;

	novi->next = p->next;
	p->next = novi;
}


void dodajXNaPocetak(Dictionary dict) {
	Word* p = dict->next;

	while (p != NULL) {
		if (p->word[0] == 't') {
			char* novaRijec = malloc(strlen(p->word) + 2);
			novaRijec[0] = 'x';
			strcpy(novaRijec + 1, p->word);

			free(p->word);
			p->word = novaRijec;
			return;
		}

		p = p->next;
	}
}

