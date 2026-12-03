
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool isDigitChar(char ch)
{
    return ch >= '0' && ch <= '9';
}

bool isAlphaChar(char ch)
{
    return (ch >= 'a' && ch <= 'z') ||
           (ch >= 'A' && ch <= 'Z') ||
           ch == '_';
}

bool isAlnumChar(char ch)
{
    return isAlphaChar(ch) || isDigitChar(ch);
}

bool isKeyword(string token)
{
    string keywords[] = {
        "int", "float", "double", "char",
        "if", "else", "while", "for",
        "return", "void", "cout", "cin"
    };

    for (string keyword : keywords)
    {
        if (token == keyword)
            return true;
    }

    return false;
}

bool isOperator(string token)
{
    string operators[] = {
        "+", "-", "*", "/", "%",
        "=", "==", "!=", "<", ">",
        "<=", ">=", "++", "--"
    };

    for (string op : operators)
    {
        if (token == op)
            return true;
    }

    return false;
}

bool isSeparator(string token)
{
    string separators[] = {
        "(", ")", "{", "}", "[", "]",
        ";", ",", "."
    };

    for (string separator : separators)
    {
        if (token == separator)
            return true;
    }

    return false;
}


bool isConstant(string token)
{
    if (token.empty())
        return false;

    bool hasDigit = false;
    bool hasDot = false;

    for (char ch : token)
    {
        if (isDigitChar(ch))
        {
            hasDigit = true;
        }
        else if (ch == '.' && !hasDot)
        {
            hasDot = true;
        }
        else
        {
            return false;
        }
    }

    return hasDigit;
}

bool isIdentifier(string token)
{
    if (token.empty() || !isAlphaChar(token[0]))
        return false;

    for (char ch : token)
    {
        if (!isAlnumChar(ch))
            return false;
    }

    return true;
}

int main()
{
    ifstream inputFile("token.txt");
    ofstream outputFile("output.txt");

    if (!inputFile.is_open())
    {
        cout << "Cannot open token.txt" << endl;
        return 1;
    }

    if (!outputFile.is_open())
    {
        cout << "Cannot create output.txt" << endl;
        return 1;
    }

    string line;
    string token;
    int lineNumber = 0;

    cout << "LEXICAL ANALYZER OUTPUT" << endl;
    cout << "-----------------------" << endl;

    while (getline(inputFile, line))
    {
        lineNumber++;
        token = "";

        for (int i = 0; i <= line.length(); i++)
        {
            if (i < line.length() && line[i] != ' ' &&
                line[i] != '\t')
            {
                token += line[i];
            }
            else
            {
                if (!token.empty())
                {
                    string type;

                    if (isKeyword(token))
                        type = "[Keyword]";
                    else if (isIdentifier(token))
                        type = "[Identifier]";
                    else if (isOperator(token))
                        type = "[Operator]";
                    else if (isSeparator(token))
                        type = "[Separator]";
                    else if (isConstant(token))
                        type = "[Constant/Literal]";
                    else
                        type = "[Unknown]";

                    string result =
                        "Line " + to_string(lineNumber) +
                        ": Token: " + token + " --> " + type;

                    cout << result << endl;
                    outputFile << result << endl;

                    token = "";
                }
            }
        }
    }

    inputFile.close();
    outputFile.close();

    cout << "\nOutput saved to output.txt" << endl;

    return 0;
}

