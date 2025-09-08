#include <stdio.h>
#include <string.h>
#include <ctype.h>

char input[999];
int i = 0;
int len = 0;
int is_binary = 1;

void space() {
	while (i < len && isspace(input[i]))
		i++;
}

char check() {
	space();
	if (i >= len)
		return '\0';
	return input[i];
}

char next() {


	space();
	if (i >= len)
		return '\0';
	return input[i++];
}

int tree_par() {
	char node;
	int count_child = 0;
	int result = 0;

	char c = check();
	if (c == '\0')
		return 0;

	if (c != '(')
		return -1;

	next();

	node = check();
	if (!isalpha(node)) {
		if (node == ')') {
			next();
			return 0;
		}
		return -1;
	}

	next();

	count_child = 0;
	while (check() != ')' && check() != '\0') {
		if (check() == '(') {
			result = tree_par();

			if (result == -1)
				return -1;

			if (result == 1)
				count_child++;
		}
		else if (isalpha(check())) {
			while (check() != ')' && check() != '\0' && check() != '(' && isalpha(check())) {
				next();
				count_child++;
			}
		}
		else
			return -1;
	}

	if (check() != ')')
		return -1;

	next();

	if (count_child > 2)
		is_binary = 0;

	return 1;
}

int main() {
	int result = 0; 

	if (!fgets(input, sizeof(input), stdin)) {
		printf("ERROR\n");
		return 0;
	}

	len = strlen(input);
	if (len > 0 && input[len - 1] == '\n') {
		input[len - 1] = '\0';
		len--;
	}

	i = 0;
	is_binary = 1;

	space();
	if (i >= len) {
		printf("ERROR\n");
		return 0;
	}

	result = tree_par();

	space();
	if (i < len) {
		printf("ERROR\n");
		return 0;
	}

	if (result == -1)
		printf("ERROR\n");
	else if (result == 1) {
		if (is_binary)
			printf("TRUE\n");
		else
			printf("FALSE\n");
	}
	else
		printf("ERROR\n");

	return 0;
}
