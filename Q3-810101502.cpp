#include <vector>
#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int minStudents(int currentUni, const vector<int> &students)
{
    int universitiesNum = students.size();

    if (currentUni >= universitiesNum - 1)
        return 0;

    int firstOption = abs(students[currentUni] - students[currentUni + 1]) + minStudents(currentUni + 1, students);
    int secondOption = -1;

    if (currentUni + 2 < universitiesNum)
    {
        secondOption = abs(students[currentUni] - students[currentUni + 2]) + minStudents(currentUni + 2, students);
    }

    if (secondOption != -1)
    {
        return min(firstOption, secondOption);
    }
    else
    {
        return firstOption;
    }
}

int main()
{
    int uniNum;
    cin >> uniNum;
    vector<int> students(uniNum);

    for (int i = 0; i < uniNum; i++)
    {
        cin >> students[i];
    }

    int minStudentsNum = minStudents(0, students);
    cout << minStudentsNum << endl;

    return 0;
}
