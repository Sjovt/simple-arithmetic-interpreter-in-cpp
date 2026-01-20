#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <cstring>

#define INPUT_LENGTH 1000
#define INT 0
#define INT_STR "INT"
#define OPERATOR 1
#define OPERATOR_STR "OPERATOR"
#define ERR -1


using namespace std;

typedef struct{
    int type;
    char operator_value;
    int number_value;
} Token;

size_t current_pos = 0;
Token current_token;

bool is_digit(char c){
    return c >= '0' && c <= '9'; 
}

bool is_operator(char c){
    return c == '+' || c == '-';
}

bool is_whitespace(char c){
    return c == ' ';
}
//tokenizer - forming a token depending on the input
void get_next_token(char *text){
    char c = text[current_pos];
    
    //ignore whitespaces
    while(is_whitespace(c)){
        c = text[++current_pos];
    }

    if(is_digit(c)){
        int current_number = c - '0';
        while (is_digit(text[++current_pos])){
            current_number *= 10;
            current_number += (text[current_pos] - '0');
        }

        current_token.type = INT;
        current_token.number_value = current_number; 
        current_token.operator_value = ' ';
    }
    else if(is_operator(c)){
        current_token.type = OPERATOR;
        current_token.operator_value = c;
        current_token.number_value = 0;
    }
    else{
        printf("Invalid token received at pos %ld: %c\n", current_pos, c);
        exit(-1);
    }
    current_pos += 1;
}

//represent the token as string in given string s
void token_str(Token token, char *s){
    sprintf(s, "Token (type=%s, number_value=%s, operator_value=%c)", token.type == INT ? INT_STR : OPERATOR_STR, token.number_value, token.operator_value);
}

//check for syntax rules
void parse(int type){
    if (current_token.type != type){
        char s[100];
        token_str(current_token, s);
        printf("Syntax error at pos %ld: Expected token of type %s, but received type %s\n", current_pos, type == INT ? INT_STR: OPERATOR_STR, s);
        exit(-1);
    }
};

int interpret(char *text){
    int result;

    get_next_token(text);
    parse(INT);
    result = current_token.number_value;
    
    size_t len = strlen(text);
    while(current_pos < len - 2){
        get_next_token(text);
        parse(OPERATOR);
        char op = current_token.operator_value;
    
        get_next_token(text);
        parse(INT);
        int operand = current_token.number_value;
        
        if (op == '+') result += operand;
        else result -= operand;
    }
    current_pos = 0;
    return result;
}

int main(){
    char s[INPUT_LENGTH];
    memset(s, 0, INPUT_LENGTH);
    printf("interpreter running...\n");
    int result;
    while (true){
        printf(">>> ");
        fgets(s, INPUT_LENGTH, stdin);
        result = interpret(s);
        printf("%d\n", result);
    }

    return 0;
}