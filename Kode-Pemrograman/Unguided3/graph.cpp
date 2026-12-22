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