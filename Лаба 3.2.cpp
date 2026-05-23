#include <iostream>
#include <string>
#include <cctype>

using namespace std;


struct numStack {
	int data;
	numStack* next;
};

bool isEmptyNumber(numStack* stack) {
	return stack == nullptr;
}

int sizeNumber(numStack* head) {
	int count = 0;
	while (head) {
		count++;
		head = head->next;
	}
	return count;
}

void pushNumber(numStack*& stack, int value) {
	numStack* newNode = new numStack;

	newNode->data = value;
	newNode->next = stack;

	stack = newNode;
}

void popNumber(numStack*& stack) {
	if (isEmptyNumber(stack)) return;

	numStack* temp = stack;
	stack = stack->next;

	delete temp;
}

int topNumber(numStack* stack) {
	if (isEmptyNumber(stack)) return 0;

	return stack->data;
}

void clearNumber(numStack*& stack) {
	while (!isEmptyNumber(stack)) popNumber(stack);
}

void printNumbers(numStack* stack) {
	numStack* temp = stack;

	while (temp) {
		cout << temp->data << ' ';
		temp = temp->next;
	}
}


struct Operation {
	char data;
	Operation* next;
};

bool isEmptyOp(Operation* stack) {
	return stack == nullptr;
}

void pushOp(Operation*& stack, char op) {
	Operation* newNode = new Operation;

	newNode->data = op;
	newNode->next = stack;

	stack = newNode;
}

void popOp(Operation*& stack) {
	if (isEmptyOp(stack)) return;

	Operation* temp = stack;

	stack = stack->next;

	delete temp;
}

char topOp(Operation* stack) {
	if (isEmptyOp(stack)) return '\0';

	return stack->data;
}

void clearOp(Operation*& stack) {
	while (!isEmptyOp(stack)) popOp(stack);
}

void printOp(Operation* stack) {
	Operation* temp = stack;

	while (temp) {
		cout << temp->data;
		temp = temp->next;
	}
}


bool isOperator(char a) {
	return a == '+' || a == '-' || a == '*' || a == '/' || a == '%' || a == '^';
}

int intPow(int base, int exp) {
	if (exp < 0) return 0;
	int res = 1;
	for (int i = 0; i < exp; i++) res *= base;
	return res;
}


struct variable {
	char name;
	int value;
	bool used;
};

void initVariables(variable vars[], int& count, string& expr) {
	for (int i = 0; i < count; ++i) vars[i].used = false;
	count = 0;
	for (int i = 0; i < expr.length(); ++i) {
		char c = expr[i];
		if (isalpha(c)) {
			bool found = false;
			for (int j = 0; j < count; ++j) {
				if (vars[j].name == c) {
					found = true;
					break;
				}
			}
			if (!found) {
				vars[count].name = c;
				vars[count].used = true;
				cout << "Введите значение переменной " << c << ": ";
				cin >> vars[count].value;
				count++;
			}
		}
	}
}

int getVariable(variable vars[], int count, char name) {
	for (int i = 0; i < count; ++i)
		if (vars[i].name == name) return vars[i].value;
	return 0;
}

int priority(char op) {
	switch (op) {
	case '+':
	case '-':
		return 1;

	case '*':
	case '/':
	case '%':
		return 2;

	case '^':
		return 3;

	case '(':
	case ')':
		return 0;

	default: return -1;
	}
}


bool validateInfix(const string& expr) {
	int paren = 0;
	bool expectOperand = true;
	for (int i = 0; i < expr.length(); ++i) {
		char c = expr[i];
		if (c == ' ') continue;
		if (c == '(') {
			if (!expectOperand) return false;
			++paren;
		}
		else if (c == ')') {
			if (expectOperand) return false;
			--paren;
			if (paren < 0) return false;
			expectOperand = false; 
		}
		else if (isOperator(c)) {
			if (expectOperand) return false;
			expectOperand = true;
		}
		else if (isdigit(c) || isalpha(c)) {
			if (!expectOperand) return false;
			expectOperand = false;
			while (i + 1 < expr.length() && isdigit(expr[i + 1])) ++i;
		}
		else return false; 
	}
	return !expectOperand && paren == 0;
}

bool validatePostfix(const string& expr) {
	int stackSize = 0;
	for (int i = 0; i < expr.length(); ++i) {
		char c = expr[i];
		if (c == ' ') continue;
		if (isdigit(c)) {
			++stackSize;
			while (i + 1 < expr.length() && isdigit(expr[i + 1])) ++i;
		}
		else if (isalpha(c)) ++stackSize;
		else if (isOperator(c)) {
			if (stackSize < 2) return false;
			--stackSize;
		}
		else return false;
	}
	return stackSize == 1;
}

bool validatePrefix(const string& expr) {
	int stackSize = 0;
	for (int i = expr.length() - 1; i >= 0; --i) {
		char c = expr[i];
		if (c == ' ') continue;
		if (isdigit(c)) {
			++stackSize;
			while (i - 1 >= 0 && isdigit(expr[i - 1])) --i;
		}
		else if (isalpha(c)) ++stackSize;
		else if (isOperator(c)) {
			if (stackSize < 2) return false;
			--stackSize;
		}
		else return false;
	}
	return stackSize == 1;
}


string exprToRPN(string expr, bool showSteps) {
	Operation* stack = nullptr;
	string result;

	for (int i = 0; i < expr.length(); i++) {
		char curr = expr[i];

		if (showSteps) cout << "Текущий символ: " << curr << endl;

		if (curr == ' ') continue;

		if (isdigit(curr)) {
			while (i < expr.length() && isdigit(expr[i])) {
				result += expr[i++];
			}
			result += ' ';
			i--;
		}

		else if (isalpha(curr)) {
			result += curr;
			result += ' ';
		}

		else if (curr == '(') {
			pushOp(stack, curr);
		}

		else if (curr == ')') {
			while (!isEmptyOp(stack) && topOp(stack) != '(') {
				result += topOp(stack);
				result += ' ';

				popOp(stack);
			}
			if (!isEmptyOp(stack)) popOp(stack);
		}

		else if (isOperator(curr)) {
			while (!isEmptyOp(stack) && topOp(stack) != '(' && (priority(topOp(stack)) > priority(curr) || (priority(topOp(stack)) == priority(curr) && curr != '^'))) {
				result += topOp(stack);
				result += ' ';

				popOp(stack);
			}
			pushOp(stack, curr);

		}

		if (showSteps) {
			cout << "Стек операторов: ";
			printOp(stack);
			cout << "\nВыходная строка: " << result << "\n---------------------\n";
		}
	}

	while (!isEmptyOp(stack)) {
		result += topOp(stack);
		result += ' ';

		popOp(stack);
	}
	clearOp(stack);
	if (showSteps) cout << "Полученное выражение: " << result << endl;

	return result;
}

string reverseExpr(string& expr) {
	string rev;

	for (int i = expr.length() - 1; i >= 0; i--) {
		char curr = expr[i];

		if (isdigit(curr)) {
			string num;

			while (i >= 0 && isdigit(expr[i])) {
				num = expr[i] + num;
				i--;
			}
			i++;
			rev += num + ' ';
		}

		else if (curr == '(') rev += ')';
		else if (curr == ')') rev += '(';
		else if (curr != ' ') rev += curr;
	}

	return rev;
}

string exprToPN(string& expr) {
	cout << "Исходное выражение: " << expr << endl;
	string rev = reverseExpr(expr);
	cout << "Инвертированная запись: " << rev << endl;
	string rpn = exprToRPN(rev, true);
	cout << "Обратная польская нотация: " << rpn << endl;
	string pn = reverseExpr(rpn);
	cout << "Прямая польская нотация: " << pn << endl;
	return pn;
}

int evaluateRPN(string& rpn, variable vars[], int varCount) {
	numStack* stack = nullptr;

	for (int i = 0; i < rpn.length(); i++) {
		char curr = rpn[i];

		if (curr == ' ') continue;

		if (isdigit(curr)) {
			int num = 0;
			while (i < rpn.length() && isdigit(rpn[i])) {
				num = num * 10 + (rpn[i] - '0');
				i++;
			}
			i--;
			pushNumber(stack, num);
			cout << "Записываем " << num << endl;
		}

		else if (isalpha(curr)) {
			int value = getVariable(vars, varCount, curr);
			pushNumber(stack, value);
			cout << "Записываем " << curr << " = " << value << "\n";
		}

		else if (isOperator(curr)) {
			if (sizeNumber(stack) < 2) {
				cout << "Недостаточно операндов для " << curr << "\n";
				clearNumber(stack);
				return 0;
			}

			int a = topNumber(stack); popNumber(stack);
			int b = topNumber(stack); popNumber(stack);
			int res;

			switch (curr) {
			case '+': res = b + a; break;
			case '-': res = b - a; break;
			case '*': res = b * a; break;
			case '/':
				if (a == 0) { cout << "Ошибка: деление на 0\n"; clearNumber(stack); return 0; }
				res = b / a; break;
			case '%': 
				if (a == 0) { cout << "Ошибка: деление на 0\n"; clearNumber(stack); return 0; }
				res = b % a;
				break;
			case '^': res = intPow(b,a); break;
			}
			cout << b << " " << curr << " " << a << " = " << res << "\n";
			pushNumber(stack, res);
		}
		cout << "Стек: ";
		printNumbers(stack);
		cout << "\n";
	}
	if (sizeNumber(stack) != 1) {
		cout << "Ошибка: некорректное выражение (лишние операнды)\n";
		clearNumber(stack);
		return 0;
	}

	int result = topNumber(stack);
	clearNumber(stack);
	return result;
}

int evaluatePN(string& pn, variable vars[], int varCount) {
	numStack* stack = nullptr;

	for (int i = pn.length() - 1; i >= 0; i--) {
		char curr = pn[i];

		if (curr == ' ') continue;

		if (isdigit(curr)) {
			int num = 0, p = 1;
			while (i >= 0 && isdigit(pn[i])) {
				num = (pn[i] - '0') * p + num;
				p *= 10; 
				i--;
			}
			i++;
			pushNumber(stack, num);
			cout << "Записываем " << num << "\n";
		}

		else if (isalpha(curr)) {
			int val = getVariable(vars, varCount, curr);
			pushNumber(stack, val);
			cout << "Записываем " << curr << " = " << val << "\n";
		}

		else if (isOperator(curr)) {
			if (isEmptyNumber(stack) || stack->next == nullptr) {
				cout << "Недостаточно операндов для " << curr << "\n";
				clearNumber(stack);
				return 0;
			}
			int left = topNumber(stack); popNumber(stack);   
			int right = topNumber(stack); popNumber(stack);  
			int res;
			switch (curr) {
			case '+': res = left + right; break;
			case '-': res = left - right; break;
			case '*': res = left * right; break;
			case '/':
				if (right == 0) { cout << "Ошибка: деление на 0\n"; clearNumber(stack); return 0; }
				res = left / right; break;
			case '%': 
				if (right == 0) { cout << "Ошибка: деление на 0\n"; clearNumber(stack); return 0; }
				res = left % right;
				break;
			case '^': res = intPow(left, right); break;
			}
			cout << left << " " << curr << " " << right << " = " << res << "\n";
			pushNumber(stack, res);
		}
		cout << "Стек: ";
		printNumbers(stack);
		cout << "\n";
	}

	if (sizeNumber(stack) != 1) {
		cout << "Ошибка: некорректное выражение (лишние операнды)\n";
		clearNumber(stack);
		return 0;
	}

	int result = topNumber(stack);
	clearNumber(stack);
	return result;
}


string RPNtoExpr(string& rpn) {
	string stack[30];
	int top = -1;

	for (int i = 0; i < rpn.length(); ++i) {
		char curr = rpn[i];

		if (curr == ' ') continue;

		if (isdigit(curr)) {
			string num;
			while (i < rpn.length() && isdigit(rpn[i])) {
				num += rpn[i++];
			}
			i--;
			stack[++top] = num;
		}
		else if (isalpha(curr)) {
			stack[++top] = string(1, curr);
		}
		else if (isOperator(curr)) {
			if (top < 1) {
				return "Ошибка в выражении";
			}
			string right = stack[top--];
			string left = stack[top--];
			string expr = "(" + left + " " + curr + " " + right + ")";
			stack[++top] = expr;
		}
	}

	if (top != 0) return "Ошибка";

	string result = stack[0];

	if (result.front() == '(' && result.back() == ')') {
		result = result.substr(1, result.length() - 2);
	}

	return result;
}

string PNtoExpr(string& pn) {
	string stack[30];
	int top = -1;

	for (int i = pn.length() - 1; i >= 0; --i) {
		char curr = pn[i];
		if (curr == ' ') continue;

		if (isdigit(curr)) {
			string num;
			while (i >= 0 && isdigit(pn[i])) {
				num = pn[i] + num;
				i--;
			}
			i++;
			stack[++top] = num;
		}
		else if (isalpha(curr)) {
			stack[++top] = string(1, curr);
		}
		else if (isOperator(curr)) {
			if (top < 1) {
				return "Ошибка в выражении";
			}
			string left = stack[top--];  
			string right = stack[top--];  
			string expr = "(" + left + " " + curr + " " + right + ")";
			stack[++top] = expr;
		}
	}
	if (top != 0) return "Ошибка";
	string result = stack[0];
	if (result.front() == '(' && result.back() == ')') {
		result = result.substr(1, result.length() - 2);
	}
	return result;
}

int main() {
	setlocale(LC_ALL, "Russian");
	int choice;

	while (true) {
		system("cls");
		cout << "1) Обратная польская нотация" << endl;
		cout << "2) Прямая польская нотация" << endl;
		cout << "0) Выход" << endl;
		cout << "Выберите пункт: ";
		cin >> choice;
		cin.ignore();
		
		if (choice == 0) break;
		if (choice != 1 && choice != 2) continue;

		int subChoice;
		string expr, notation;
		bool haveExpr = false, haveNotation = false;
		variable vars[30];
		int varCount = 0;

		while (true) {
			system("cls");
			cout << "1. Ввод выражения\n";
			cout << "2. Просмотр выражения и нотации\n";
			cout << "3. Пошаговое преобразование\n";
			cout << "4. Вычисление\n";
			cout << "5. Ввести нотацию\n";
			cout << "0. Назад\n";
			cout << "Выбор: ";
			cin >> subChoice;
			cin.ignore();

			if (subChoice == 0) break;

			switch (subChoice) {
			case 1: {
				system("cls");
				cout << "Введите выражение: ";
				getline(cin, expr);

				string clean;
				for (size_t i = 0; i < expr.size(); ++i)
					if (expr[i] != ' ') clean += expr[i];
				expr = clean;

				if (!validateInfix(expr)) {
					cout << "Некорректное выражение!\n";
					haveExpr = false;
					haveNotation = false;
				}
				else {
					cout << "Выражение корректно.\n";
					initVariables(vars, varCount, expr);
					if (choice == 1) {
						notation = exprToRPN(expr, false);
					}
					else {
						notation = exprToPN(expr);
					}
					haveExpr = true;
					haveNotation = true;
				}
				cout << "\nНажмите Enter...";
				cin.get();
				break;
			}

			case 2: {
				system("cls");
				if (!haveExpr) {
					cout << "Выражение не введено.\n";
				}
				else {
					cout << "Исходное: " << expr << "\n";
					cout << "Нотация: " << notation << "\n";
				}
				cout << "\nНажмите Enter...";
				cin.get();
				break;
			}
			case 3: {
				system("cls");
				if (!haveExpr) {
					cout << "Выражение не введено.\n";
				}
				else {
					if (choice == 1) {
						exprToRPN(expr, true);
					}
					else {
						exprToPN(expr);
					}
				}
				cout << "\nНажмите Enter...";
				cin.get();
				break;
			}

			case 4: {
				system("cls");
				if (!haveNotation) {
					cout << "Сначала выполните преобразование.\n";
				}
				else {
					if (choice == 1) {
						if (!validatePostfix(notation)) {
							cout << "Ошибка: некорректная постфиксная запись!\n";
						}
						else {
							int res = evaluateRPN(notation, vars, varCount);
							cout << "Результат: " << res << "\n";
						}
					}
					else {
						if (!validatePrefix(notation)) {
							cout << "Ошибка: некорректная префиксная запись!\n";
						}
						else {
							int res = evaluatePN(notation, vars, varCount);
							cout << "Результат: " << res << "\n";
						}
					}
				}
				cout << "\nНажмите Enter...";
				cin.get();
				break;
			}
			case 5: {
				if (choice == 1) {
					system("cls");
					cout << "Введите ОПН: ";
					string postfixExpr;
					getline(cin, postfixExpr);

					if (!validatePostfix(postfixExpr)) {
						cout << "Некорректная запись!\n";
					}
					else {
						initVariables(vars, varCount, postfixExpr);
						string infix = RPNtoExpr(postfixExpr);
						cout << "Выражение: " << infix << "\n";
						int res = evaluateRPN(postfixExpr, vars, varCount);
						cout << "Результат: " << res << "\n";
					}
					cout << "\nНажмите Enter...";
					cin.get();
					break;
				}
				
				else if (choice == 2) {
					system("cls");
					cout << "Введите ППН: ";
					string prefixExpr;
					getline(cin, prefixExpr);

					if (!validatePrefix(prefixExpr)) {
						cout << "Некорректная запись!\n";
					}
					else {
						initVariables(vars, varCount, prefixExpr);
						string infix = PNtoExpr(prefixExpr);
						cout << "Выражение: " << infix << "\n";
						int res = evaluatePN(prefixExpr, vars, varCount);
						cout << "Результат: " << res << "\n";
					}
					cout << "\nНажмите Enter...";
					cin.get();
					break;
				}
			}
			default: {
				system("cls");
				cout << "Неверный выбор. Попробуйте снова.\n";
				system("pause");
				system("cls");
			}
			}
		}
	}

	return 0;
}