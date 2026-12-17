#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "dictionary.h"

int readWord(FILE *fd, char *buffer){
	int c;
	
	do {
		c = fgetc(fd);				
		if(c == EOF)
			return 0;
	} while(!isalpha(c));

	do {
		*buffer = tolower(c);
		buffer++;
		c = fgetc(fd);
		if(c == 146)
			c = '\'';
	} while(isalpha(c) || c == '\'');

	*buffer = '\0';
	return 1;
}


int main(){
	FILE *fd;
	char buffer[1024];
	Dictionary dict;
	Dictionary copy;
	Dictionary d1, d2;
			
	fd = fopen("liar.txt", "rt");
	if(fd == NULL)
	{
		printf("Error opening file.\n");
		return 1;
	}

	dict = create();

	while(readWord(fd, buffer))
	{
		add(dict, buffer);
	}

	fclose(fd);

	print(dict);

	copy = copyDictionary(dict);

	filterDictionary(copy, filter);

	splitDictionary(dict, &d1, &d2, filter);

	shuffleDictionary(dict);

	destroy(copy);
	destroy(d1);
	destroy(d2);
	destroy(dict);

	return 0;
}