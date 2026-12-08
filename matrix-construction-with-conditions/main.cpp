#include <iostream>
#include <vector>
#include <utility>

using namespace std;

bool buildPositions(int k, const vector<pair<int, int>>& conditions, vector<int>& position)
{
    position.assign(k + 1, 0);

    for (int round = 0; round < k; round++)
    {
        bool changed = false;

        for (const auto& condition : conditions)
        {
            int x = condition.first;
            int y = condition.second;

            if (position[y] < position[x] + 1)
            {
                position[y] = position[x] + 1;
                changed = true;
            }
        }

        if (!changed)
        {
            break;
        }

        if (round == k - 1)
        {
            return false;
        }
    }

    vector<int> count(k, 0);

    for (int value = 1; value <= k; value++)
    {
        if (position[value] < 0 || position[value] >= k)
        {
            return false;
        }

        count[position[value]]++;
    }

    for (int amount : count)
    {
        if (amount != 1)
        {
            return false;
        }
    }

    return true;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k, n, m;
    cin >> k >> n >> m;

    vector<pair<int, int>> rowConditions(n);
    vector<pair<int, int>> colConditions(m);

    for (int i = 0; i < n; i++)
    {
        cin >> rowConditions[i].first >> rowConditions[i].second;
    }

    for (int i = 0; i < m; i++)
    {
        cin >> colConditions[i].first >> colConditions[i].second;
    }

    vector<int> rowPosition;
    vector<int> colPosition;

    if (!buildPositions(k, rowConditions, rowPosition))
    {
        cout << -1 << '\n';
        return 0;
    }

    if (!buildPositions(k, colConditions, colPosition))
    {
        cout << -1 << '\n';
        return 0;
    }

    vector<vector<int>> matrix(k, vector<int>(k, 0));

    for (int value = 1; value <= k; value++)
    {
        matrix[rowPosition[value]][colPosition[value]] = value;
    }

    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < k; j++)
        {
            if (j > 0)
            {
                cout << ' ';
            }

            cout << matrix[i][j];
        }

        cout << '\n';
    }

    return 0;
}
