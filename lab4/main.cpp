#include "lib.h"

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

struct Person {
    std::string name;
    int age;
    bool operator<(const Person &o) const { return age < o.age; }
    bool operator==(const Person &o) const { return name == o.name && age == o.age; }
};

std::ostream &operator<<(std::ostream &os, const Person &p) {
    return os << p.name << "(" << p.age << ")";
}

void testSelectionSort() {
    std::vector<int> v{5, 4, 9, 1, 3};
    selectionSort(v.begin(), v.end());
    assert((v == std::vector<int>{1, 3, 4, 5, 9}));

    int arr[] = {5, 2, 8, 1};
    selectionSort(arr, arr + 4, std::greater<int>());
    assert(arr[0] == 8 && arr[3] == 1);

    std::vector<Person> people{{"Bob", 30}, {"Ann", 20}, {"Carl", 25}};
    selectionSort(people.begin(), people.end(), [](const Person &a, const Person &b){ return a.age < b.age; });
    assert(people[0].name == "Ann" && people[2].name == "Bob");
    std::cout << "Selection sort: OK\n";
}

void testBucketSort() {
    std::vector<int> v{42, 32, 33, 52, 37, 47, 51};
    bucketSort(v.begin(), v.end());
    assert((v == std::vector<int>{32, 33, 37, 42, 47, 51, 52}));
    for(auto el = v.begin(); el != v.end(); el++) {
      std::cout << *el << " ";
    }
    std::cout << '\n';


    std::vector<int> one{7};
    bucketSort(one.begin(), one.end());
    assert(one[0] == 7);

    std::vector<int> same{3, 3, 3};
    bucketSort(same.begin(), same.end());
    assert((same == std::vector<int>{3, 3, 3}));
    std::cout << "Bucket sort: OK\n";
}

void testGraph() {
    Graph<std::string> g;
    assert(g.empty());
    auto a = g.addVertex("A");
    auto b = g.addVertex("B");
    auto c = g.addVertex("C");
    assert(g.vertexCount() == 3);
    assert(g.hasVertex(a) && g.hasVertex(b));
    assert(!g.hasVertex(99));

    g.addEdge(a, b);
    g.addEdge(b, c);
    assert(g.edgeCount() == 2);
    assert(g.hasEdge(a, b));
    assert(g.hasEdge(b, a)); // undirected
    assert(!g.hasEdge(a, c));
    assert(g.vertexDegree(b) == 2);
    assert(g.edgeDegree(a, b) == 1);

    // vertex iterators
    std::vector<std::string> names;
    for (auto it = g.vertexBegin(); it != g.vertexEnd(); ++it) names.push_back(g.vertexValue(*it));
    assert((names == std::vector<std::string>{"A", "B", "C"}));
    std::vector<std::string> rnames;
    for (auto it = g.vertexRBegin(); it != g.vertexREnd(); ++it) rnames.push_back(g.vertexValue(*it));
    assert((rnames == std::vector<std::string>{"C", "B", "A"}));

    // edge iterators
    int edgeSeen = 0;
    for (auto it = g.edgeBegin(); it != g.edgeEnd(); ++it) edgeSeen++;
    assert(edgeSeen == 2);
    edgeSeen = 0;
    for (auto it = g.edgeCRBegin(); it != g.edgeCREnd(); ++it) edgeSeen++;
    assert(edgeSeen == 2);

    // incident/adjacent iterators
    int inc = 0;
    for (auto it = g.incidentBegin(b); it != g.incidentEnd(b); ++it) inc++;
    assert(inc == 2);
    int adj = 0;
    for (auto it = g.adjacentBegin(b); it != g.adjacentEnd(b); ++it) adj++;
    assert(adj == 2);

    // copy/compare
    Graph<std::string> g2 = g;
    assert(g == g2);
    g2.addEdge(a, c);
    assert(g != g2);

    // removal by edge iterator
    auto eit = g.edgeBegin();
    auto e = *eit;
    g.removeEdge(eit);
    assert(!g.hasEdge(e.first, e.second));
    assert(g.edgeCount() == 1);

    // removal by vertex iterator
    auto vit = g.vertexBegin(); // remove A (index 0)
    g.removeVertex(vit);
    assert(g.vertexCount() == 2);

    g.clear();
    assert(g.empty());

    // output via operator<< and iteration
    Graph<int> gi;
    auto x = gi.addVertex(10); auto y = gi.addVertex(20); gi.addEdge(x, y);
    std::cout << "Graph print: " << gi << "\n";

    // exceptions
    bool thrown = false;
    try { gi.addEdge(0, 5); } catch (const std::out_of_range &) { thrown = true; }
    assert(thrown);
    thrown = false;
    try { gi.removeEdge(0, 0); } catch (const std::out_of_range &) { thrown = true; }
    assert(thrown);

    std::cout << "Graph: OK\n";
}

int main() {
    std::cout << "Lab 4 variant 5 demo/tests\n";
    testSelectionSort();
    testBucketSort();
    testGraph();
    std::cout << "All checks passed.\n";
    return 0;
}
