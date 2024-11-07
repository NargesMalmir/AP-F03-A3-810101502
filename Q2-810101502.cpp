
#include <iostream>
#include <vector>
#include <set>
#include <string>

using namespace std;

const char ADD = '+';
const char SUB = '-';
const char MUL = '*';



int calculate(int n1, int n2, char op)
{
    if (op == ADD)
        return n1 + n2;
    if (op == SUB)
        return n1 - n2;
    if (op == MUL)
        return n1 * n2;
    return 0;
}

set<int> computeDistinctResult(const string &expression, int start, int end)
{
    set<int> results;

    string subExpression = expression.substr(start, end - start + 1);
    if (subExpression.find_first_of("+-*") == string ::npos)
    {
        results.insert(stoi(subExpression));
        return results;
    }

    for (int i = start; i <= end; i++)
    {
        char op = expression[i];
        if (op == ADD || op == SUB || op == MUL)
        {
            set<int> leftComputation = computeDistinctResult(expression, start, i - 1);
            set<int> rightComputation = computeDistinctResult(expression, i + 1, end);

            for (int left : leftComputation)
            {
                for (int right : rightComputation)
                {
                    results.insert(calculate(left, right, op));
                }
            }
        }
    }
    return results;
}

int main()
{
    int n;
    cin >> n;
    string expression;
    cin >> expression;
    
    set<int> distinctResults = computeDistinctResult(expression, 0, expression.size() - 1);
    cout << distinctResults.size() << endl;
    return 0;
}
