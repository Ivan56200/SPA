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