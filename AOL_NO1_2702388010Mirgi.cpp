#include<stdio.h>
#include<string.h>

void reverse(char input[], int len){
	int temp;
	for(int i = 0; i < len / 2; i++){
		temp = input[i];
		input[i] = input[len - i - 1];
		input[len - i - 1] = temp;	
	}
}

void convert(char input[], int len){
	reverse(input, len);
	for(int i = 0; i < len; i++){
		if(input[i] >= 'a' && input[i] <= 'z'){
			input[i] -= 32;
		}else if(input[i] >= 'A' && input[i] <= 'Z'){
			input[i] += 32;
		}
	}
}

int main(){
	
	char input[150];
	gets(input);
	
	int len = strlen(input);
	convert(input, len);
	printf("%s", input);
	
	return 0;
}
