// stdio.h gives us printf, FILE, fopen, fgetc, ungetc, fclose
#include <stdio.h>
// string.h gives us strcmp, strcpy, strlen, strchr
#include <string.h>
// ctype.h gives us isalpha, isdigit, isalnum, isspace (they check what kind of character it is)
#include <ctype.h>
// stdlib.h gives us strtod (converts text to a decimal number)
#include <stdlib.h>

// This is a list of all 32 C keywords. Each keyword is a string.
char *keywords[] = {"auto","break","case","char","const","continue","default","do","double","else","enum","extern","float","for","goto","if","int","long","register","return","short","signed","sizeof","static","struct","switch","typedef","union","unsigned","void","volatile","while"};
// A Symbol is one row of the symbol table: a variable name and its data type
struct Symbol { char name[100]; char type[20]; };
// The symbol table itself: space for 100 rows
struct Symbol table[100];
// How many rows are filled in the table right now (starts at 0)
int count = 0;

// Checks if a word is a keyword. Returns 1 for yes, 0 for no.
int isKeyword(char token[]) {
    // Go through all 32 keywords one by one
    for (int i = 0; i < 32; i++)
        // strcmp gives 0 when both words are exactly the same, so it is a keyword
        if (strcmp(token, keywords[i]) == 0) return 1;
    // We checked all keywords and none matched, so it is not a keyword
    return 0;
}
// Checks if a word is a valid identifier (a name). Returns 1 for yes, 0 for no.
int isIdentifier(char token[]) {
    // Keywords cannot be used as names, so reject them
    if (isKeyword(token)) return 0;
    // A name must start with a letter or underscore. If not, reject it
    if (!isalpha(token[0]) && token[0] != '_') return 0;
    // Check the remaining characters, starting from the second one, until the end of the word
    for (int i = 1; token[i] != '\0'; i++)
        // Every other character must be a letter, digit or underscore. If not, reject
        if (!isalnum(token[i]) && token[i] != '_') return 0;
    // Everything was fine, so it is an identifier
    return 1;
}
// Checks if a token is an operator. Returns 1 for yes, 0 for no.
int isOperator(char token[]) {
    // List of all operators we accept
    char *operators[] = {"+","-","*","/","%","=","==","!=","<",">","<=",">=","++","--","+=","-=","*=","/=","%=","&&","||","!","&","|","^","~","<<",">>","&=","|=","^=","<<=",">>=","->","?",":"};
    // Count how many operators are in the list (total size divided by size of one item)
    int n = sizeof(operators) / sizeof(operators[0]);
    // Go through the operator list one by one
    for (int i = 0; i < n; i++)
        // If the token is exactly equal to one of them, it is an operator
        if (strcmp(token, operators[i]) == 0) return 1;
    // No match, so it is not an operator
    return 0;
}
// Checks if a token is a literal (a fixed value like 10, 2.5, "Hi", 'A'). Returns 1 or 0.
int isLiteral(char token[]) {
    // Find the length of the token
    int len = strlen(token);
    // This pointer will be used by strtod to tell us where the number ended
    char *end;
    // If it starts and ends with a double quote, it is a string literal
    if (len >= 2 && token[0] == '"' && token[len-1] == '"') return 1;
    // If it starts and ends with a single quote, it is a character literal
    if (len >= 2 && token[0] == '\'' && token[len-1] == '\'') return 1;
    // If it starts with a digit or a dot, it may be a number
    if (isdigit(token[0]) || token[0] == '.') {
        // Try to convert the token to a number. "end" will point to where conversion stopped
        strtod(token, &end);
        // If at least something was converted and we reached the end of the token, it is a pure number
        if (end != token && *end == '\0') return 1;
    }
    // None of the above matched, so it is not a literal
    return 0;
}
// Checks if a token is a delimiter. Returns 1 for yes, 0 for no.
int isDelimiter(char token[]) {
    // It must be exactly one character long, and that character must be found in the string ";,(){}[]."
    return strlen(token) == 1 && strchr(";,(){}[].", token[0]) != NULL;
}
// Checks if a word is a data type like int or float. Returns 1 for yes, 0 for no.
int isDatatype(char token[]) {
    // Returns 1 if the word equals any one of these six types
    return strcmp(token,"int")==0 || strcmp(token,"float")==0 || strcmp(token,"double")==0 || strcmp(token,"char")==0 || strcmp(token,"long")==0 || strcmp(token,"short")==0;
}
// Adds a variable name and its type to the symbol table (only if it is not already there)
void addSymbol(char name[], char type[]) {
    // Go through the rows already stored
    for (int i=0; i<count; i++)
        // If this name is already in the table, do nothing and leave the function
        if (strcmp(table[i].name,name)==0) return;
    // Add only if the table still has space (less than 100 rows)
    if (count<100) {
        // Copy the name into the next free row
        strcpy(table[count].name,name);
        // Copy the type into the same row
        strcpy(table[count].type,type);
        // One more row is now filled
        count++;
    }
}
// Extract one token from the file.
// Reads the next token from the file and stores it in "token". Returns 1 if got one, 0 if file ended.
int getToken(FILE *fp, char token[]) {
    // ch = current character, next = the character after it, i = position in token. We use int so EOF works properly
    int ch, next, i=0;
    // Skip whitespace, comments and directives.
    // Keep looping until we find the first real character of a token
    while (1) {
        // Read one character from the file
        ch=fgetc(fp);
        // If the file has ended, there are no more tokens, so return 0
        if (ch==EOF) return 0;
        // If it is a space, tab or newline, skip it and read the next character
        if (isspace(ch)) continue;
        // If it is '#' (like #include), it is a directive line
        if (ch=='#') {
            // Read and throw away characters until the end of that line (or end of file)
            while ((ch=fgetc(fp))!='\n' && ch!=EOF) {}
            // Go back to the top of the loop to look for the next character
            continue;
        }
        // If it is '/', it could be a comment or the division operator
        if (ch=='/') {
            // Read the next character to find out which one
            next=fgetc(fp);
            // "//" means a single-line comment
            if (next=='/') {
                // Throw away everything until the end of the line
                while ((ch=fgetc(fp))!='\n' && ch!=EOF) {}
                // Go back and look for the next real character
                continue;
            }
            // "/*" means a multi-line comment
            if (next=='*') {
                // prev remembers the previous character, so we can spot the "*/" ending
                int prev=0;
                // Keep reading characters until the file ends
                while ((ch=fgetc(fp))!=EOF) {
                    // If the previous one was '*' and this one is '/', the comment has ended
                    if (prev=='*' && ch=='/') break;
                    // Remember this character for the next round
                    prev=ch;
                }
                // Comment is finished, go back and look for the next real character
                continue;
            }
            // It was not a comment, so put the extra character back into the file for later
            if (next!=EOF) ungetc(next,fp);
        }
        // We found a real character that starts a token, so stop skipping
        break;
    }
    // If it starts with a letter or underscore, it is a word (keyword or identifier)
    if (isalpha(ch) || ch=='_') {
        // Do at least once: add the character, then read the next one
        do {
            // Store the character in token (only if there is space, max 99 characters)
            if (i<99) token[i++]=ch;
            // Read the next character
            ch=fgetc(fp);
        // Keep going while characters are letters, digits or underscores
        } while (isalnum(ch) || ch=='_');
        // The last character did not belong to the word, so put it back for the next token
        if (ch!=EOF) ungetc(ch,fp);
    // Else if it starts with a digit, it is a number
    } else if (isdigit(ch)) {
        // Do at least once: add the character, then read the next one
        do {
            // Store the character in token (only if there is space)
            if (i<99) token[i++]=ch;
            // Read the next character
            ch=fgetc(fp);
        // Keep going while it is a digit or a dot (for numbers like 2.5)
        } while (isdigit(ch) || ch=='.');
        // The last character did not belong to the number, so put it back
        if (ch!=EOF) ungetc(ch,fp);
    // Else if it starts with " or ', it is a string or character literal
    } else if (ch=='"' || ch=='\'') {
        // Remember which quote we started with, so we know which one ends it
        int quote=ch;
        // Store the opening quote in token
        token[i++]=ch;
        // Keep reading characters until the file ends
        while ((ch=fgetc(fp))!=EOF) {
            // Store the character in token (only if there is space)
            if (i<99) token[i++]=ch;
            // A backslash means the next character is special, like \n or \"
            if (ch=='\\') {
                // Read the character after the backslash
                ch=fgetc(fp);
                // If the file ended suddenly, stop
                if (ch==EOF) break;
                // Store that character too, so it is not mistaken for the closing quote
                if (i<99) token[i++]=ch;
                // Go on to the next character
                continue;
            }
            // If this is the same quote we started with, the literal has ended
            if (ch==quote) break;
        }
    // Else if it is one of the operator characters, handle the operator
    } else if (strchr("+-*/%=!<>&|^~?:",ch)) {
        // Store the first operator character
        token[i++]=ch;
        // Read the next character to see if it makes a 2-character operator, like == or <=
        next=fgetc(fp);
        // Only continue if the file has not ended
        if (next!=EOF) {
            // Temporarily add the next character after the first one
            token[i]=next;
            // End the string, so token now holds both characters, like "=="
            token[i+1]='\0';
            // If these two characters together form a valid operator
            if (isOperator(token)) {
                // Keep the second character as part of the token
                i++;
                // Special case: "<<" or ">>" might be followed by '=' (making <<= or >>=)
                if (strcmp(token,"<<")==0 || strcmp(token,">>")==0) {
                    // Read one more character
                    next=fgetc(fp);
                    // If it is '=', add it to the token
                    if (next=='=') token[i++]=next;
                    // Otherwise put it back for the next token
                    else if (next!=EOF) ungetc(next,fp);
                }
            // The two characters do not form an operator, so put the second one back
            } else ungetc(next,fp);
        }
    // Anything else (like ; , ( ) { }) is a single-character token. Just store it
    } else token[i++]=ch;
    // End the token with '\0' so it becomes a proper string
    token[i]='\0';
    // Tell the caller we successfully got a token
    return 1;
}
// The program starts here
int main(void) {
    // fp is the file pointer used to read the input file
    FILE *fp;
    // token holds the current token. datatype remembers the last type seen (like "int"), starts empty
    char token[100], datatype[20]="";
    // expectVariable is 1 when the next identifier is probably a variable name. next is a helper character
    int expectVariable=0, next;
    // Open the file "input.c" for reading
    fp=fopen("input.c","r");
    // If the file could not be opened, tell the user and stop the program
    if (fp==NULL) { printf("File not found!\n"); return 1; }
    // Print the heading of the output table (%-20s means left-align in 20 spaces)
    printf("%-20s %s\n","TOKEN","TYPE");
    // Print a line under the heading
    printf("-----------------------------------\n");
    // Keep getting tokens until the file ends (getToken returns 0)
    while (getToken(fp,token)) {
        // If the token is a keyword
        if (isKeyword(token)) {
            // Print it with the label Keyword
            printf("%-20s Keyword\n",token);
            // If it is also a data type like int or float
            if (isDatatype(token)) {
                // Remember this type, because variable names usually come after it
                strcpy(datatype,token);
                // The next identifier is probably a variable, so set this to 1
                expectVariable=1;
            }
        // Else if the token is an identifier
        } else if (isIdentifier(token)) {
            // Print it with the label Identifier
            printf("%-20s Identifier\n",token);
            // If we are expecting a variable name (we just saw a data type)
            if (expectVariable) {
                // Read ahead, skipping spaces, to find the next real character
                do { next=fgetc(fp); } while (isspace(next));
                // If the next character is not '(' it is a variable, so add it to the symbol table
                if (next!='(') addSymbol(token,datatype);
                // If it is '(' it is a function name (like main), so forget the type
                else datatype[0]='\0';
                // Put the character back so it is read again as a normal token
                if (next!=EOF) ungetc(next,fp);
                // We handled this identifier, so stop expecting a variable for now
                expectVariable=0;
            }
        // Else if the token is an operator, print it with the label Operator
        } else if (isOperator(token)) printf("%-20s Operator\n",token);
        // Else if the token is a literal, print it with the label Literal
        else if (isLiteral(token)) printf("%-20s Literal\n",token);
        // Else if the token is a delimiter
        else if (isDelimiter(token)) {
            // Print it with the label Delimiter
            printf("%-20s Delimiter\n",token);
            // A comma after a data type means another variable follows, like: int a, b;
            if (strcmp(token,",")==0 && datatype[0]!='\0') expectVariable=1;
            // A ; or { or ) means the declaration is over
            if (strcmp(token,";")==0 || strcmp(token,"{")==0 || strcmp(token,")")==0) {
                // Forget the current data type
                datatype[0]='\0';
                // Stop expecting a variable name
                expectVariable=0;
            }
        // If it matched nothing above, print it as Unknown
        } else printf("%-20s Unknown\n",token);
    }
    // Close the file, we are done reading
    fclose(fp);
    // Print the heading of the symbol table
    printf("\nSYMBOL TABLE\n-----------------------------------\n");
    // Print the column names of the symbol table
    printf("%-20s %s\n","VARIABLE","DATA TYPE");
    // Go through every stored row and print the name and type
    for (int i=0;i<count;i++) printf("%-20s %s\n",table[i].name,table[i].type);
    // Return 0 to say the program finished normally
    return 0;
}
