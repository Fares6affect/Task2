#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <numbers>
using namespace std;

struct Node {
    double x;
    double y;
    Node(double x,double y):x(x),y(y){}
};

int main()
{
    vector<Node> nodes;
    ifstream inFileData("Data.txt");
    if (!inFileData.is_open())
        throw runtime_error("FILE ERROR");
    string line;
    while (getline(inFileData, line)) {
        stringstream ss(line);
        double x, y;
        if (ss >> x >> y)
            nodes.emplace_back(x,y);
    }
    if (!nodes.size())
        throw runtime_error("NOT ENOUGH DATA ERROR");
    sort(nodes.begin(),
        nodes.end(),
        [](const Node& a, const Node& b) {
            return a.x < b.x;
        }
    );
    for (size_t i = 0; i < nodes.size(); i++) {
        if (!isfinite(nodes[i].x) || !isfinite(nodes[i].y))
            throw runtime_error("INF DATA ERROR");
        if (i > 0 && nodes[i].x == nodes[i - 1].x)
            throw runtime_error("DUP X DATA ERROR");
    }
    size_t n = 2;
    double xMin = nodes.front().x, xMax = nodes.back().x;
    double error = +INFINITY;
    double newError = +INFINITY;

    vector<double> bestks;
    double bestError = INFINITY;
    size_t bestN = 0;
    do{
        error = newError;
        vector<Node> chebNodes;
        chebNodes.reserve(n);
        for (size_t i = 0; i < n; i++) {
            double t = cos((2.0 * i + 1.0) * numbers::pi / (2.0 * n));
            double xt = (xMin + xMax) / 2 + (xMax - xMin) * t / 2;
            size_t l = 0, r = nodes.size() - 1;
            while (r - l > 1) {
                size_t m = (r + l) / 2;
                if (nodes[m].x <= xt)
                    l = m;
                else r = m;
            }
            if (nodes[l].x == xt)
                chebNodes.emplace_back(xt, nodes[l].y);
            else if (nodes[r].x == xt)
                chebNodes.emplace_back(xt, nodes[r].y);
            else
                chebNodes.emplace_back(xt, nodes[l].y + (nodes[r].y - nodes[l].y) * (xt - nodes[l].x) / (nodes[r].x - nodes[l].x));
        }
        sort(chebNodes.begin(),
            chebNodes.end(),
            [](const Node& a, const Node& b) {
                return a.x < b.x;
            }
        );
        for (Node& d : chebNodes)
            cout << d.x << " " << d.y << endl;
        vector<double> ks(n, 0.0);
        for (size_t i = 0; i < n; i++) {
            double a = 1.0;
            vector<double> sks1(n, 0.0);
            vector<double> sks2(n, 0.0);
            sks1[0] = 1.0;
            size_t size = 1;
            for (size_t j = 0; j < n; j++) {
                if (j == i)
                    continue;
                a *= (chebNodes[i].x - chebNodes[j].x);
                fill(sks2.begin(), sks2.end(), 0.0);
                for (size_t k = 1; k < size; k++)
                    sks2[k] = sks1[k - 1] - sks1[k] * chebNodes[j].x;
                sks2[0] = -sks1[0] * chebNodes[j].x;
                sks2[size] = sks1[size - 1];
                swap(sks1, sks2);
                size++;
            }
            double alpha = chebNodes[i].y / a;
            for (size_t k = 0; k < size; k++)
                ks[k] += alpha * sks1[k];
        }
        for (size_t i = 0; i < ks.size(); i++)
            cout << to_string(ks[i]) + (i > 0 ? i > 1 ? "*x^" + to_string(i) : "*x" : "") + "+";
        cout << endl << endl;

        newError = 0.0;
        for (const Node& node : nodes) {
            double answer = 0.0;
            for (size_t i = ks.size(); i-- > 0;)
                answer = answer * node.x + ks[i];
            newError += (node.y - answer)* (node.y - answer);
        }
        newError = sqrt(newError / nodes.size());
        if (newError < bestError) {
            bestError = newError;
            swap(ks, bestks);
            bestN = n;
        }
        n++;
    } while (newError < error);
    for (size_t i = 0; i < bestks.size(); i++)
        cout << to_string(bestks[i]) + (i > 0 ? i > 1 ? "*x^" + to_string(i) : "*x" : "") + "+";
    cout << endl << endl;
    for (const Node& node : nodes) {
        double answer = 0.0;
        for (size_t i = bestks.size(); i-- > 0;)
            answer = answer * node.x + bestks[i];
        cout << node.x << " " << answer << endl;
    }
}