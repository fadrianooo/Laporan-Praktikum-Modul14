# <h1 align="center">Laporan Praktikum Modul 14 Struktur Data </h1>
<p align="center">Fadriano Bumindra Abiyyu - 109082500170</p>

## Dasar Teori
### A. Graph <br/>
Graph adalah himpunan tidak kosong dari node (vertex) dan garis penghubung (edge)[2]. Graph dapat berarah atau tidak berarah, dan pada graph tidak berarah, jika node A terhubung dengan node B maka B juga terhubung dengan A[2].
#### 1. Jenis Graph
Pada graph berarah setiap edge memiliki arah, sedangkan pada graph tidak berarah edge dapat dilalui dari kedua arah[1][2].
#### 2. Representasi Graph
Graph dapat direpresentasikan dengan array 2 dimensi (matriks ketetanggaan) atau multi linked list, dan pada praktikum ini dipakai multi linked list karena sifatnya yang dinamis[2].
### B. Penelusuran Graph <br/>
Penelusuran graph adalah proses mengunjungi seluruh node pada graph, dan dua metodenya adalah BFS dan DFS[1][2].
#### 1. Breadth First Search (BFS)
BFS menelusuri graph secara melebar, yaitu mengunjungi semua tetangga terdekat lebih dahulu dengan bantuan queue[1][2].
#### 2. Depth First Search (DFS)
DFS menelusuri graph sedalam mungkin pada satu cabang lalu kembali ke node sebelumnya, dengan bantuan stack atau rekursi[1][2].

## Guided 

### graph.h (Guided)

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
```

Kode tersebut berisi deklarasi tipe data graph berupa struct ElmNode yang menyimpan info, visited, pointer firstEdge, dan Next, serta struct ElmEdge yang menyimpan pointer ke node tujuan. File ini juga memuat prototype fungsi untuk membuat graph, menambah dan menghapus node, menghubungkan node, serta penelusuran BFS dan DFS.

### graph.cpp (Guided)

```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>

using namespace std;
void CreateGraph(Graph &G)
{
    G.First = NULL;
}
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge;
        node1->firstEdge = Edge1;
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}
void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        {
            if (PrevE == NULL)
            {
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

void DeleteNode(Graph &G, infoGraph X)
{
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus);
        nodeLainnya = nodeLainnya->Next;
    }
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;
    if (G.First == nodeHapus)
    {
        G.First = nodeHapus->Next;
    }
    else
    {
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }
    delete nodeHapus;
}
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " ";
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}
void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```

Kode tersebut berisi implementasi fungsi-fungsi pada graph tidak berarah. Fungsi ConnectNode membuat edge secara bolak-balik antara dua node, DeleteNode menghapus node beserta edge yang berhubungan dengannya, sedangkan PrintBFS memakai queue dan PrintDFS memakai stack untuk menelusuri graph.

### main.cpp (Guided)

```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```

Kode tersebut berisi program utama yang membuat node A sampai F lalu menghubungkannya, kemudian menampilkan adjacency list dan hasil penelusuran BFS serta DFS. Setelah itu node E dihapus, dan adjacency list serta hasil penelusuran ditampilkan kembali.

## Unguided 

### 1. Buatlah ADT Graph tidak berarah file “graph.h”. Buatlah implementasi ADT Graph pada file “graph.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”.

#### graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
adrNode FindNode(Graph G, infoGraph X);

#endif
```

#### graph.cpp

```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = Nil;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = Nil;
    P->Next = Nil;
    if (G.first == Nil) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != Nil) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}
static void TambahEdge(adrNode N1, adrNode N2) {
    adrEdge E = new ElmEdge;
    E->Node = N2;
    E->Next = Nil;
    if (N1->firstEdge == Nil) {
        N1->firstEdge = E;
    } else {
        adrEdge Q = N1->firstEdge;
        while (Q->Next != Nil) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}
void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != Nil && N2 != Nil) {
        TambahEdge(N1, N2);
        TambahEdge(N2, N1);
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return Nil;
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != Nil) {
        cout << "Node " << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != Nil) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}
```

#### main.cpp

```C++
#include <iostream>
#include "graph.h"

using namespace std;

int main() {
    Graph G;
    CreateGraph(G);
    for (char c = 'A'; c <= 'H'; c++) {
        InsertNode(G, c);
    }
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'B'));
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'C'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'D'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'E'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'F'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'G'));
    ConnectNode(FindNode(G, 'D'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'E'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'F'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'G'), FindNode(G, 'H'));

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);

    return 0;
}
```

##### Output
![Output Unguided 1](https://github.com/fadrianooo/Laporan-Praktikum-Modul14/blob/main/Output-Unguided/Output-Unguided1.png)

File graph.h berisi deklarasi ADT graph tidak berarah sesuai soal. Struct ElmNode menyimpan info bertipe char, visited, pointer firstEdge ke list edge, dan pointer Next ke node berikutnya, sedangkan struct ElmEdge menyimpan pointer Node tujuan dan Next. File ini juga memuat prototype CreateGraph, InsertNode, ConnectNode, dan PrintInfoGraph, serta FindNode sebagai fungsi bantu untuk mencari alamat node.

File graph.cpp berisi implementasi fungsi-fungsi tersebut. InsertNode menambahkan node di bagian akhir list node, dan ConnectNode membuat dua edge sekaligus (N1 ke N2 dan N2 ke N1) karena graph tidak berarah. PrintInfoGraph menampilkan setiap node beserta node-node yang terhubung dengannya.

File main.cpp berisi pengujian graph sesuai Gambar 14-14. Program membuat node A sampai H, lalu menghubungkannya dengan 10 edge, yaitu A-B, A-C, B-D, B-E, C-F, C-G, D-H, E-H, F-H, dan G-H. Hasilnya berupa adjacency list, misalnya node A terhubung ke B dan C, sedangkan node H terhubung ke D, E, F, dan G.

### 2. Buatlah prosedur untuk menampilkan hasil penelusuran DFS. prosedur PrintDFS (Graph G, adrNode N);

#### graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
adrNode FindNode(Graph G, infoGraph X);
void ResetVisited(Graph &G);
void PrintDFS(Graph G, adrNode N);
#endif
```

#### graph.cpp

```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = Nil;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = Nil;
    P->Next = Nil;
    if (G.first == Nil) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != Nil) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}
static void TambahEdge(adrNode N1, adrNode N2) {
    adrEdge E = new ElmEdge;
    E->Node = N2;
    E->Next = Nil;
    if (N1->firstEdge == Nil) {
        N1->firstEdge = E;
    } else {
        adrEdge Q = N1->firstEdge;
        while (Q->Next != Nil) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}
void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != Nil && N2 != Nil) {
        TambahEdge(N1, N2);
        TambahEdge(N2, N1);
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return Nil;
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != Nil) {
        cout << "Node " << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != Nil) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != Nil) {
        P->visited = 0;
        P = P->Next;
    }
}
static void DFSRekursif(adrNode N) {
    N->visited = 1;
    cout << N->info << " ";
    adrEdge E = N->firstEdge;
    while (E != Nil) {
        if (E->Node->visited == 0) {
            DFSRekursif(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (N == Nil) {
        cout << "Node awal tidak ditemukan" << endl;
        return;
    }
    ResetVisited(G);
    DFSRekursif(N);
    cout << endl;
}
```

#### main.cpp

```C++
#include <iostream>
#include "graph.h"

using namespace std;

int main() {
    Graph G;
    CreateGraph(G);
    for (char c = 'A'; c <= 'H'; c++) {
        InsertNode(G, c);
    }
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'B'));
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'C'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'D'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'E'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'F'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'G'));
    ConnectNode(FindNode(G, 'D'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'E'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'F'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'G'), FindNode(G, 'H'));

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;
    cout << "=== PENELUSURAN DFS (mulai dari A) ===" << endl;
    PrintDFS(G, FindNode(G, 'A'));
    return 0;
}
```

##### Output
![Output Unguided 2](https://github.com/fadrianooo/Laporan-Praktikum-Modul14/blob/main/Output-Unguided/Output-Unguided2.png)

Kode tersebut berisi deklarasi yang sama seperti pada Unguided 1 dengan tambahan prototype ResetVisited dan PrintDFS.

File graph.cpp berisi implementasi sebelumnya dengan tambahan prosedur penelusuran DFS. ResetVisited mengembalikan semua nilai visited menjadi 0 agar penelusuran selalu dimulai dari awal. PrintDFS memanggil fungsi rekursif yang menandai node sebagai visited, menampilkannya, lalu menelusuri tetangganya yang belum dikunjungi satu per satu.

File main.cpp membentuk graph yang sama seperti Unguided 1, lalu memanggil PrintDFS dengan node awal A. Hasil penelusuran adalah A B D H E F C G, yang sesuai dengan urutan DFS pada modul. Urutan ini terjadi karena program masuk sedalam mungkin dari A ke B, D, dan H, lalu kembali dan melanjutkan ke E, F, C, dan G.

### 3. Buatlah prosedur untuk menampilkan hasil penelusuran BFS. prosedur PrintBFS (Graph G, adrNode N);

#### graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
adrNode FindNode(Graph G, infoGraph X);
void ResetVisited(Graph &G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);
#endif
```

#### graph.cpp

```C++
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = Nil;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = Nil;
    P->Next = Nil;
    if (G.first == Nil) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != Nil) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}
static void TambahEdge(adrNode N1, adrNode N2) {
    adrEdge E = new ElmEdge;
    E->Node = N2;
    E->Next = Nil;
    if (N1->firstEdge == Nil) {
        N1->firstEdge = E;
    } else {
        adrEdge Q = N1->firstEdge;
        while (Q->Next != Nil) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}
void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != Nil && N2 != Nil) {
        TambahEdge(N1, N2);
        TambahEdge(N2, N1);
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return Nil;
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != Nil) {
        cout << "Node " << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != Nil) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != Nil) {
        P->visited = 0;
        P = P->Next;
    }
}
static void DFSRekursif(adrNode N) {
    N->visited = 1;
    cout << N->info << " ";
    adrEdge E = N->firstEdge;
    while (E != Nil) {
        if (E->Node->visited == 0) {
            DFSRekursif(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (N == Nil) {
        cout << "Node awal tidak ditemukan" << endl;
        return;
    }
    ResetVisited(G);
    DFSRekursif(N);
    cout << endl;
}
void PrintBFS(Graph G, adrNode N) {
    if (N == Nil) {
        cout << "Node awal tidak ditemukan" << endl;
        return;
    }
    ResetVisited(G);
    int jumlah = 0;
    adrNode P = G.first;
    while (P != Nil) {
        jumlah++;
        P = P->Next;
    }
    adrNode *antrian = new adrNode[jumlah];
    int head = 0, tail = 0;
    antrian[tail++] = N;
    N->visited = 1;
    while (head < tail) {
        adrNode X = antrian[head++];
        cout << X->info << " ";
        adrEdge E = X->firstEdge;
        while (E != Nil) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                antrian[tail++] = E->Node;
            }
            E = E->Next;
        }
    }
    cout << endl;
    delete[] antrian;
}
```

#### main.cpp

```C++
#include <iostream>
#include "graph.h"

using namespace std;

int main() {
    Graph G;
    CreateGraph(G);
    for (char c = 'A'; c <= 'H'; c++) {
        InsertNode(G, c);
    }
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'B'));
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'C'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'D'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'E'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'F'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'G'));
    ConnectNode(FindNode(G, 'D'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'E'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'F'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'G'), FindNode(G, 'H'));

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;
    cout << "=== PENELUSURAN DFS (mulai dari A) ===" << endl;
    PrintDFS(G, FindNode(G, 'A'));
    cout << endl;
    cout << "=== PENELUSURAN BFS (mulai dari A) ===" << endl;
    PrintBFS(G, FindNode(G, 'A'));
    return 0;
}
```

##### Output
![Output Unguided 3](https://github.com/fadrianooo/Laporan-Praktikum-Modul14/blob/main/Output-Unguided/Output-Unguided3.png)

Kode tersebut berisi deklarasi yang sama seperti pada Unguided 2 dengan tambahan prototype PrintBFS.

File graph.cpp berisi implementasi sebelumnya dengan tambahan prosedur penelusuran BFS. PrintBFS memakai queue dari array bertipe adrNode, dimulai dengan memasukkan node awal dan menandainya visited. Setiap node yang keluar dari queue ditampilkan, lalu tetangganya yang belum dikunjungi dimasukkan ke bagian belakang queue.

File main.cpp membentuk graph yang sama seperti sebelumnya, lalu memanggil PrintDFS dan PrintBFS dengan node awal A. Hasil BFS adalah A B C D E F G H, yaitu penelusuran per level: A, lalu B dan C, lalu D, E, F, dan G, dan terakhir H. Urutan ini sesuai dengan hasil BFS pada modul.

## Kesimpulan
Graph adalah himpunan node dan edge, dan pada graph tidak berarah hubungan antar node berlaku bolak-balik. Pada praktikum ini graph direpresentasikan dengan multi linked list, yaitu list node yang masing-masing memiliki list edge. Penelusuran BFS memakai queue sehingga node dikunjungi per level, sedangkan DFS memakai rekursi sehingga node dikunjungi sedalam mungkin lebih dahulu. Hasil percobaan pada Gambar 14-14 menunjukkan urutan DFS A B D H E F C G dan urutan BFS A B C D E F G H.

## Referensi
[1] Prasetyo, T. B., Sintiari, N. L. D., & Telaumbanua, K. (2026). "Analisis Komparatif Pola Traversal BFS dan DFS pada Graf Jaringan Jalan Nyata untuk Sistem Distribusi Kurir". Jurnal Sifo Mikroskil (JSM), Vol. 27, No. 1, April 2026, hlm. 127-146. DOI: https://doi.org/10.55601/jsm.v27i1.1941. Diakses pada 22 Desember 2026 melalui https://ejurnal.mikroskil.ac.id/index.php/jsm/article/download/1941/pdf. <br>
[2] Fakultas Informatika, Telkom University. (n.d.). "Modul 14: Graph". Modul Praktikum Struktur Data. Informatics Lab.