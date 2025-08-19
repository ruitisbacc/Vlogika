#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define VALID_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ!<>=|&()"

typedef enum {
    TOKEN_VARIABLE,
    TOKEN_NEGATION,
    TOKEN_AND,
    TOKEN_OR,
    TOKEN_IMPLICATION,
    TOKEN_EQUIVALENCE,
    TOKEN_LEFT_PAREN,
    TOKEN_RIGHT_PAREN,
    TOKEN_END,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value;
} Token;

int is_valid(char c)
{
	return strchr(VALID_CHARS, c) != NULL;
}

Token* tokenize(const char* formula, int* token_count)
{
	int len = strlen(formula);
	Token* tokens = (Token*)malloc(sizeof(Token) * (len + 1));
	if (!tokens)
	{
		fprintf(stderr, "Memory allocation failed for tokens\n");
		return NULL;
	}
	
	int token_index = 0;
	int i = 0;
	
	while (i < len)
	{
		char c = formula[i];
		
		if (isalpha(c))
		{
			tokens[token_index].type = TOKEN_VARIABLE;
			tokens[token_index].value = c;
			token_index++;
			i++;
		}
		else if (c == '!')
		{
			tokens[token_index].type = TOKEN_NEGATION;
			tokens[token_index].value = 0;
			token_index++;
			i++;
		}
		else if (c == '&' && i + 1 < len && formula[i + 1] == '&')
		{
			tokens[token_index].type = TOKEN_AND;
			tokens[token_index].value = 0;
			token_index++;
			i += 2;
		}
		else if (c == '|' && i + 1 < len && formula[i + 1] == '|')
		{
			tokens[token_index].type = TOKEN_OR;
			tokens[token_index].value = 0;
			token_index++;
			i += 2;
		}
		else if (c == '<' && i + 2 < len && formula[i + 1] == '=' && formula[i + 2] == '>')
		{
			tokens[token_index].type = TOKEN_EQUIVALENCE;
			tokens[token_index].value = 0;
			token_index++;
			i += 3;
		}
		else if (c == '=' && i + 1 < len && formula[i + 1] == '>')
		{
			tokens[token_index].type = TOKEN_IMPLICATION;
			tokens[token_index].value = 0;
			token_index++;
			i += 2;
		}
		else if (c == '(')
		{
			tokens[token_index].type = TOKEN_LEFT_PAREN;
			tokens[token_index].value = 0;
			token_index++;
			i++;
		}
		else if (c == ')')
		{
			tokens[token_index].type = TOKEN_RIGHT_PAREN;
			tokens[token_index].value = 0;
			token_index++;
			i++;
		}
		else
		{
			tokens[token_index].type = TOKEN_UNKNOWN;
			tokens[token_index].value = c;
			token_index++;
			i++;
		}
	}
	
	tokens[token_index].type = TOKEN_END;
	tokens[token_index].value = 0;
	token_index++;
	
	*token_count = token_index;
	return tokens;
}

void print_tokens(Token* tokens, int count)
{
	printf("Tokens found (%d):\n", count);
	for (int i = 0; i < count; i++)
	{
		printf("  [%d] ", i);
		switch (tokens[i].type)
		{
			case TOKEN_VARIABLE:
				printf("VARIABLE: '%c'", tokens[i].value);
				break;
			case TOKEN_NEGATION:
				printf("NEGATION: '!'");
				break;
			case TOKEN_AND:
				printf("AND: '&&'");
				break;
			case TOKEN_OR:
				printf("OR: '||'");
				break;
			case TOKEN_IMPLICATION:
				printf("IMPLICATION: '=>'");
				break;
			case TOKEN_EQUIVALENCE:
				printf("EQUIVALENCE: '<=>'");
				break;
			case TOKEN_LEFT_PAREN:
				printf("LEFT_PAREN: '('");
				break;
			case TOKEN_RIGHT_PAREN:
				printf("RIGHT_PAREN: ')'");
				break;
			case TOKEN_END:
				printf("END");
				break;
			case TOKEN_UNKNOWN:
				printf("UNKNOWN: '%c'", tokens[i].value);
				break;
		}
		printf("\n");
	}
	printf("\n");
}

int validate_parentheses(const char* formula)
{
	int open_count = 0;
	int close_count = 0;
	int balance = 0;
	
	for (int i = 0; formula[i] != '\0'; i++)
	{
		if (formula[i] == '(')
		{
			open_count++;
			balance++;
		}
		else if (formula[i] == ')')
		{
			close_count++;
			balance--;
			if (balance < 0)
			{
				fprintf(stderr, "Error: Closing parenthesis ')' without matching opening parenthesis '('\n");
				return 0;
			}
		}
	}
	
	if (open_count != close_count)
	{
		fprintf(stderr, "Error: Mismatched parentheses - found %d opening '(' and %d closing ')' parentheses\n", 
				open_count, close_count);
		return 0;
	}
	
	return 1;
}

char* read_formula(void)
{
	char* line = NULL;
	size_t len = 0;
	ssize_t nread;
	printf("Enter your formula please: ");
	nread = getline(&line, &len, stdin);
	if (nread == -1)
	{
		perror("Input parse failed, please try again\n");
		free(line);
		return NULL;
	}
	char* cleaned = (char*)malloc(sizeof(char)*(nread*2+1));
	if (!cleaned)
	{
		perror("Memory error occured, please try again.\n");
		free(line);
		return NULL;
	}
	size_t j = 0;
	for (size_t i = 0; i<(size_t)nread; i++)
	{
		char c = line[i];
		if (isspace(c) || c == '\n')
		{
			continue;
		}
		
		if (c == '&')
		{
			if (i + 1 < (size_t)nread && line[i + 1] == '&')
			{
				cleaned[j++] = c;
				cleaned[j++] = line[++i];
			}
			else
			{
				printf("Auto-correction: '&' -> '&&'\n");
				cleaned[j++] = '&';
				cleaned[j++] = '&';
			}
			continue;
		}
		
		if (c == '|')
		{
			if (i + 1 < (size_t)nread && line[i + 1] == '|')
			{
				cleaned[j++] = c;
				cleaned[j++] = line[++i];
			}
			else
			{
				printf("Auto-correction: '|' -> '||'\n");
				cleaned[j++] = '|';
				cleaned[j++] = '|';
			}
			continue;
		}
		
		if (!is_valid(c))
		{
			fprintf(stderr, "Forbidden char spotted: %c", c);
			free(line);
			free(cleaned);
			return NULL;
		}
		cleaned[j] = c;
		j++;
	}
	cleaned[j] = '\0';
	
	if (!validate_parentheses(cleaned))
	{
		free(line);
		free(cleaned);
		return NULL;
	}
	
	free(line);
	return cleaned;
}

void print_header()
{
    printf("\n");
    printf("  ██████╗ ██╗   ██╗██╗████████╗██╗   ██╗██╗     \n");
    printf("  ██╔══██╗██║   ██║██║╚══██╔══╝██║   ██║██║     \n");
    printf("  ██████╔╝██║   ██║██║   ██║   ██║   ██║██║     \n");
    printf("  ██╔══██╗██║   ██║██║   ██║   ╚██╗ ██╔╝██║     \n");
    printf("  ██║  ██║╚██████╔╝██║   ██║    ╚████╔╝ ███████╗\n");
    printf("  ╚═╝  ╚═╝ ╚═════╝ ╚═╝   ╚═╝     ╚═══╝  ╚══════╝\n");
    printf("\n");
    printf("      ╔═══════════════════════════════════════╗\n");
    printf("      ║    PROPOSITIONAL LOGIC ANALYZER       ║\n");
    printf("      ║           Version 1.0                 ║\n");
    printf("      ╚═══════════════════════════════════════╝\n");
    printf("\n");
}

void wait_for_enter()
{
    printf("Press ENTER to continue...");
    while (getchar() != '\n');
}

void print_rules()
{
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║                    SYNTAX RULES                          ║\n");
    printf("╠══════════════════════════════════════════════════════════╣\n");
    printf("║                                                          ║\n");
    printf("║  VARIABLES (Propositional symbols):                      ║\n");
    printf("║    • Uppercase: A, B, C, D, ...                          ║\n");
    printf("║    • Lowercase: a, b, c, d, ...                          ║\n");
    printf("║                                                          ║\n");
    printf("║  LOGICAL OPERATORS:                                      ║\n");
    printf("║    • Negation:      !A         (NOT A)                   ║\n");
    printf("║    • Conjunction:   A && B     (A AND B)                 ║\n");
    printf("║    • Disjunction:   A || B     (A OR B)                  ║\n");
    printf("║    • Implication:   A => B     (IF A THEN B)             ║\n");
    printf("║    • Equivalence:   A <=> B    (A IF AND ONLY IF B)      ║\n");
    printf("║                                                          ║\n");
    printf("║  GROUPING:                                               ║\n");
    printf("║    • Use parentheses to specify evaluation order         ║\n");
    printf("║    • Example: (A && B) || (!C => D)                      ║\n");
    printf("║                                                          ║\n");
    printf("║  IMPORTANT NOTES:                                        ║\n");
    printf("║    • No spaces in negation: !A (correct), ! A (wrong)    ║\n");
    printf("║    • Operators are case-sensitive (a != A)               ║\n");
    printf("║    • Use parentheses when in doubt about precedence      ║\n");
    printf("║                                                          ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("EXAMPLES:\n");
    printf("  Simple:     A && B\n");
    printf("  Complex:    (!(A && B) || C) => (D <=> E)\n");
    printf("  Negation:   !A || !(B && C)\n");
    printf("  Mixed:      (A => B) && (C || !D) <=> E\n");
    printf("\n");
}

int main(void)
{
    print_header();
    wait_for_enter();
    print_rules();
    
    printf("Program ready for formula input and analysis...\n");

    char* formula = read_formula();
    if (!formula)
    {
    	fprintf(stderr, "Error parsing input\n");
    	return EXIT_FAILURE;
    }
    
    printf("Formula successfully parsed: %s\n", formula);
    
    int token_count;
    Token* tokens = tokenize(formula, &token_count);
    if (!tokens)
    {
        fprintf(stderr, "Error during tokenization\n");
        free(formula);
        return EXIT_FAILURE;
    }
    
    print_tokens(tokens, token_count);
    
    free(tokens);
    free(formula);
    
    return EXIT_SUCCESS;
}