//Name:Ahsan Khhan
//Reg No:B25F0879AI166
// Name: Muhammad Jameel
// Reg No: B25F0242AI028
#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <algorithm>
#ifdef _WIN32
#include <windows.h>
#endif
#if __cplusplus >= 201103L
#include <chrono>
#else
#include <ctime>
#endif
using namespace std;
const int N = 100, P = 30, D = 10;
const char* STN[] = {"Pending", "In Progress", "Delivered", "No Route"};
const char* PRN[] = {"", "Emergency", "Express", "Standard"};
struct Delivery { int id; string cust, parcel; int from, to, pri, st, drone; };
struct Drone { string name; int st, cur; };
long steps = 0;
const int COL[] = {14, 11, 10, 12};
void color(int c) {
#ifdef _WIN32
SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
#else
(void)c;
#endif
}
double nowUs() {
#if __cplusplus >= 201103L
return chrono::duration<double, micro>(chrono::high_resolution_clock::now().time_since_epoch()).count();
#else
return clock() * 1000000.0 / CLOCKS_PER_SEC;
#endif
}
int readInt(string p, int lo, int hi) {
string s;
while (cout << p, getline(cin, s)) {
bool ok = !s.empty() && s.size() < 8;
for (size_t i = 0; i < s.size(); i++) if (s[i] < '0' || s[i] > '9') ok = false;
if (ok) { int v = atoi(s.c_str()); if (v >= lo && v <= hi) return v; }
cout << "Invalid, enter " << lo << "-" << hi << ".\n";
}
return lo;
}
string readStr(string p) { string s; do { cout << p; if (!getline(cin, s)) return "Unknown"; } while (s.empty()); return s; }
struct Stack { int a[P], top; Stack() { top = -1; } bool empty() { return top < 0; } void push(int v) { a[++top] = v; } int pop() { return a[top--]; } };
struct Queue { int a[N], f, r; Queue() { f = r = 0; } bool empty() { return f == r; } void push(int v) { a[r++] = v; } int front() { return a[f]; } int pop() { int v = a[f++]; if (f == r) f = r = 0; return v; } };
struct CQ { int a[D], f, c; CQ() { f = c = 0; } void push(int v) { a[(f + c++) % D] = v; } int pop() { int v = a[f]; f = (f + 1) % D; c--; return v; } };   //
struct Item
{
  int id, pri; };
Item hp[N]; 
  int hn = 0;
bool hi(Item a, Item b) 
{
 return a.pri != b.pri ? a.pri < b.pri : a.id < b.id; 
}
void hpush(Item x) 
{
 int i = hn++; hp[i] = x; 
while (i > 0 && hi(hp[i], hp[(i - 1) / 2])) 
{ 
  swap(hp[i], hp[(i - 1) / 2]); 
i = (i - 1) / 2; } 
}
Item hpop() {
Item t = hp[0]; hp[0] = hp[--hn]; int i = 0;
while (true) {
int l = 2 * i + 1, r = l + 1, b = i;
if (l < hn && hi(hp[l], hp[b])) b = l;
if (r < hn && hi(hp[r], hp[b])) b = r;
if (b == i) break;
swap(hp[i], hp[b]); 
i = b;
}
return t;
}
Queue rq;
struct Adj { int to; Adj* nx; };
Adj* adj[P]; string pn[P]; int pc = 0;
int findPlace(string s) 
{
for (int i = 0; i < pc; i++) if (pn[i] == s) return i; 
 return -1; 
 }
bool addPlace(string s) 
{ 
if (s.empty() || pc == P || findPlace(s) >= 0) return false; pn[pc] = s; 
  adj[pc++] = NULL; return true; }
bool addEdge(int u, int v) {
if (u < 0 || v < 0 || u >= pc || v >= pc || u == v) return false;
for (Adj* p = adj[u]; 
 p; p = p->nx) if (p->to == v) return false;  //
Adj* a = new Adj; 
a->to = v; 
  a->nx = adj[u]; 
   adj[u] = a;   //
Adj* b = new Adj;
 b->to = u; 
  b->nx = adj[v]; 
    adj[v] = b;//
return true;
}
void showPlaces() {
for (int i = 0; i < pc; i++) {
cout << "  " << i << ". " << pn[i] << "  ->";
for (Adj* p = adj[i]; p; p = p->nx) cout << (p == adj[i] ? " " : ", ") << pn[p->to];
cout << "\n";
}}
bool bfs(int s, int g, Stack& route) {
bool vis[P] = {false}; int par[P]; Queue q;
vis[s] = true; par[s] = -1; q.push(s);
while (!q.empty()) {
int u = q.pop(); 
if (u == g) break;
  for (Adj* p = adj[u]; 
  p; 
  p = p->nx)
{ 
 steps++; 
if (!vis[p->to]) { vis[p->to] = true; 
  par[p->to] = u; 
   q.push(p->to); } 
}
}
if (!vis[g]) return false;
for (int a = g; a != -1; 
  a = par[a]) route.push(a);
return true;
}
int printRoute(Stack& r) { int h = r.top; 
  while (!r.empty())
 { 
 cout << pn[r.pop()] << (r.empty() ? "" : " -> "); }
 cout << "\n"; return h; }
void dfs(int u, bool vis[], int& c) {
vis[u] = true; cout << (c++ ? " -> " : "") << pn[u];
for (Adj* p = adj[u]; p; p = p->nx) { steps++; if (!vis[p->to]) dfs(p->to, vis, c); }
}
struct Node { Delivery d; 
  Node* nx; 
};
Node *head = NULL, *tail = NULL; 
int cnt = 0, added = 0;
Delivery* append(const Delivery& d) 
{ 
Node* n = new Node; 
  n->d = d; 
  n->nx = NULL; 
if (!head) head = n; 
   else tail->nx = n; 
tail = n; 
cnt++; 
return &n->d;
 }
Delivery* findLin(int id) 
{
 for (Node* p = head; 
p; p = p->nx) { steps++; 
if (p->d.id == id) return &p->d; }
 return NULL; 
 }
void delRec(int id) {
Node *prev = NULL, *c = head;
while (c && c->d.id != id) 
 { prev = c; c = c->nx; }
if (!c) return;
if (prev) prev->nx = c->nx; 
   else head = c->nx;
if (c == tail) tail = prev;
   delete c; cnt--;
}
int countSt(int st) 
{ int c = 0; for (Node* p = head; p; p = p->nx) if (p->d.st == st) c++; return c; }
struct T { int id; 
  Delivery* r; T *l, *rt; 
  };
T* root = NULL;
T* ins(T* t, int id, Delivery* r) 
{
if (!t) { t = new T; t->id = id; t->r = r; t->l = t->rt = NULL; return t; 
}
if (id < t->id) t->l = ins(t->l, id, r); 
else t->rt = ins(t->rt, id, r);
return t;
}
Delivery* srch(int id) { T* t = root; 
while (t) { steps++; 
  if (id == t->id) return t->r; 
   t = id < t->id ? t->l : t->rt; } 
return NULL; 
}
T* rem(T* t, int id) {
if (!t) return NULL;
if (id < t->id) t->l = rem(t->l, id);
else if (id > t->id) t->rt = rem(t->rt, id);
else 
{
   if (!t->l) { T* x = t->rt; delete t; return x; }
    if (!t->rt) { T* x = t->l; delete t; return x; 
	}
T* m = t->rt; while (m->l) m = m->l;
t->id = m->id; t->r = m->r; t->rt = rem(t->rt, m->id);
}
return t;
}
void inorder(T* t, int& c) { if (!t) return; 
  inorder(t->l, c); 
  cout << (c++ ? ", " : "") << t->id; inorder(t->rt, c); 
}
Delivery tmpArr[N];
int K(const Delivery& d, int k) { return k == 1 ? d.id : k == 2 ? d.pri : d.st; }
bool bef(const Delivery& a, const Delivery& b, int k) 
{ return K(a, k) != K(b, k) ? K(a, k) < K(b, k) : a.id < b.id; 
   }
void ids(int pass, Delivery a[], int n) 
 { cout << "  Pass " << pass << ":";  
for (int i = 0; i < n; i++) cout << " " << a[i].id; cout << "\n"; 
}
void selSort(Delivery a[], int n, int k, bool sh) {
for (int i = 0; i < n - 1; i++) {
int m = i;
for (int j = i + 1; j < n; j++) 
{
 steps++; if (bef(a[j], a[m], k)) m = j; }
   swap(a[i], a[m]); 
if (sh) ids(i + 1, a, n);
}
}
void insSort(Delivery a[], int n, int k, bool sh) {
for (int i = 1; i < n; i++) 
{
Delivery c = a[i]; int j = i - 1;
while (j >= 0) { steps++; if (!bef(c, a[j], k)) break; 
    a[j + 1] = a[j]; j--; }
    a[j + 1] = c; if (sh) ids(i, a, n);
}
}
void bubSort(Delivery a[], int n, int k, bool sh) {
for (int i = 0; i < n - 1; i++) {
bool sw = false;
for (int j = 0; j < n - 1 - i; j++) 
{ steps++; 
if (bef(a[j + 1], a[j], k)) { swap(a[j], a[j + 1]); sw = true; } 
  }
if (sh) ids(i + 1, a, n);
if (!sw) break;
}
}
void mrg(Delivery a[], int lo, int hi, int k) 
{
if (lo >= hi) return;
   int mid = (lo + hi) / 2, i = lo, j = mid + 1, x = lo;
mrg(a, lo, mid, k); 
mrg(a, mid + 1, hi, k);
while (i <= mid && j <= hi) 
{
   steps++; tmpArr[x++] = bef(a[j], a[i], k) ? a[j++] : a[i++]; 
   }
while (i <= mid) tmpArr[x++] = a[i++];
while (j <= hi) tmpArr[x++] = a[j++];
for (x = lo; x <= hi; x++) a[x] = tmpArr[x];
}
void runSort(int alg, Delivery a[], int n, int k, bool sh) { if (alg == 1) selSort(a, n, k, sh); 
else if (alg == 2) insSort(a, n, k, sh); 
    else if (alg == 3) bubSort(a, n, k, sh); 
	else mrg(a, 0, n - 1, k); }
double timeSort(int alg, Delivery base[], int n, int k) 
{
   Delivery w[N]; double t0 = nowUs();
for (int r = 0; r < 1000; r++) 
{ 
for (int i = 0; i < n; i++) w[i] = base[i]; 
    steps = 0; 
    runSort(alg, w, n, k, false); 
}
return (nowUs() - t0) / 1000;
}
Drone dr[D]; int dn = 0; CQ ring;
bool addDrone(string s) { if (dn == D || s.empty()) return false; dr[dn].name = s; 
    dr[dn].st = 0; dr[dn].cur = 0; ring.push(dn++); 
return true; }
int pickDrone() 
{ for (int i = 0; i < dn; i++) { int x = ring.pop(); ring.push(x); 
  steps++; if (dr[x].st == 0) return x; 
  } 
return -1; 
}
bool addDel(int id, string c, int f, int t, string p, int pr) {
if (added >= N || id < 1 || srch(id)) return false;
Delivery d; d.id = id; d.cust = c; d.from = f; d.to = t; d.parcel = p; d.pri = pr; d.st = 0; d.drone = 0;
root = ins(root, id, append(d)); added++;
if (pr <= 2) { Item it; it.id = id; it.pri = pr; hpush(it); } else rq.push(id);
return true;
}
void hdr() { cout << left << setw(7) << "ID" << setw(10) << "Customer" << setw(15) << "Pickup" << setw(15) << "Dest" << setw(11) << "Parcel" << setw(11) << "Priority" << setw(7) << "Drone" << "Status\n"; }
void row(const Delivery& d) {
cout << left << setw(7) << d.id << setw(10) << d.cust << setw(15) << pn[d.from] << setw(15) << pn[d.to] << setw(11) << d.parcel << setw(11) << PRN[d.pri];
if (d.drone) cout << 'D' << setw(6) << d.drone; else cout << setw(7) << "-";
color(COL[d.st]); cout << STN[d.st]; color(7); cout << "\n";
}
void menuAdd() {
if (pc < 2) { cout << "Add 2 locations first.\n"; return; }
int id = readInt("Order ID: ", 1, 99999);
if (srch(id)) { cout << "ID already exists.\n"; return; }
string c = readStr("Customer: "); showPlaces();
int f = readInt("Pickup no: ", 0, pc - 1), t = readInt("Destination no: ", 0, pc - 1);
if (f == t) { cout << "Pickup and destination are same.\n"; return; }
string p = readStr("Parcel: ");
int pr = readInt("Urgency (1 Emergency, 2 Express, 3 Standard): ", 1, 3);
if (addDel(id, c, f, t, p, pr)) cout << "Added to " << (pr <= 2 ? "PRIORITY" : "REGULAR") << " queue.\n"; else cout << "Delivery limit reached.\n";
}
void menuRoute() {
if (pc < 2) { cout << "Add 2 locations first.\n"; return; }
showPlaces(); int a = readInt("From no: ", 0, pc - 1), b = readInt("To no: ", 0, pc - 1);
Stack r; steps = 0;
if (!bfs(a, b, r)) { cout << "No route found.\n"; return; }
cout << "Route (BFS): "; int h = printRoute(r); cout << "Hops: " << h << " | BFS steps: " << steps << "\n";
}
void menuDFS() {
showPlaces(); int s = readInt("Start no: ", 0, pc - 1), c = 0; bool vis[P] = {false}; steps = 0;
cout << "Reachable (DFS): "; dfs(s, vis, c); cout << "\nCount: " << c << " of " << pc << " | DFS steps: " << steps << "\n";
}
void menuAssign() {
if (hn == 0 && rq.empty()) { cout << "No pending deliveries.\n"; return; }
int d = pickDrone();
if (d < 0) { cout << "No drone available. Request stays pending.\n"; return; }
bool urgent = hn > 0; int id = urgent ? hp[0].id : rq.front();
Delivery* r = srch(id); Stack route; bool ok = bfs(r->from, r->to, route);
if (urgent) hpop(); else rq.pop();
if (!ok) { r->st = 3; cout << "Order " << id << ": no route. Marked 'No Route'.\n"; return; }
r->st = 1; r->drone = d + 1; dr[d].st = 1; dr[d].cur = id;
cout << "Order " << id << " (" << r->cust << ", " << PRN[r->pri] << ") from " << (urgent ? "PRIORITY" : "REGULAR") << " queue\n";
cout << "Drone: D" << d + 1 << " (" << dr[d].name << ")\nRoute: "; int h = printRoute(route); cout << "Hops: " << h << " | Status: In Progress\n";
}
void menuSort() {
if (cnt == 0) { cout << "No deliveries.\n"; return; }
Delivery base[N], w[N]; int n = 0;
for (Node* p = head; p; p = p->nx) base[n++] = p->d;
int k = readInt("Sort by (1 ID, 2 Priority, 3 Status): ", 1, 3);
int a = readInt("Algorithm (1 Selection, 2 Insertion, 3 Bubble, 4 Merge, 5 Compare all): ", 1, 5);
const char* an[] = {"", "Selection Sort", "Insertion Sort", "Bubble Sort", "Merge Sort"}; const char* bo[] = {"", "O(n^2)", "O(n^2)", "O(n^2)", "O(n log n)"};
for (int i = 0; i < n; i++) w[i] = base[i];
if (a <= 3 && n <= 9) { cout << "Array after each pass:\n"; runSort(a, w, n, k, true); for (int i = 0; i < n; i++) w[i] = base[i]; }
if (a == 5) { cout << left << setw(16) << "Algorithm" << setw(8) << "Steps" << setw(14) << "Time(us)" << "Big-O\n"; }
for (int x = (a == 5 ? 1 : a); x <= (a == 5 ? 4 : a); x++) {
double t = timeSort(x, base, n, k);
cout << left << setw(16) << an[x] << setw(8) << steps << setw(14) << fixed << setprecision(2) << t << bo[x] << "\n";
}
for (int i = 0; i < n; i++) w[i] = base[i];
runSort(4, w, n, k, false);
cout << "\nSorted result:\n"; hdr(); for (int i = 0; i < n; i++) row(w[i]);
}
void menuSearch() {
if (readInt("1. Search by ID  2. List IDs sorted (BST in-order): ", 1, 2) == 2) { int c = 0; cout << "IDs: "; inorder(root, c); cout << "\n"; return; }
int id = readInt("Delivery ID: ", 1, 99999);
steps = 0; Delivery* r = srch(id); long b = steps; steps = 0; findLin(id);
if (r) { hdr(); row(*r); } else cout << "Not Found.\n";
cout << "Steps -> BST: " << b << " | Linked list: " << steps << "\n";
}
void menuView() {
for (int s = 0; s < 4; s++) {
cout << "\n[" << STN[s] << "] " << countSt(s) << " record(s)\n";
if (countSt(s)) hdr();
for (Node* p = head; p; p = p->nx) if (p->d.st == s) row(p->d);
}
}
void menuDrones()
{
if (!dn) { cout << "No drones registered.\n"; return; }
cout << left << setw(5) << "ID" << setw(12) << "Name" << setw(13) << "Status" << "Delivery\n";
for (int i = 0; i < dn; i++) { cout << left << setw(5) << i + 1 << setw(12) << dr[i].name; color(dr[i].st ? 12 : 10); cout << setw(13) << (dr[i].st ? "Delivering" : "Available"); color(7); if (dr[i].cur) cout << dr[i].cur; else cout << "-"; cout << "\n"; }
cout << "Rotation order:"; for (int i = 0; i < ring.c; i++) cout << " D" << ring.a[(ring.f + i) % D] + 1; cout << "\n";
}
void menuComplete() {
Delivery* r = srch(readInt("Order ID to mark delivered: ", 1, 99999));
if (!r || r->st != 1) { cout << "Order not found or not In Progress.\n"; return; }
r->st = 2; dr[r->drone - 1].st = 0; dr[r->drone - 1].cur = 0; cout << "Delivered. Drone D" << r->drone << " is available.\n";
}
void menuModify() {
Delivery* r = srch(readInt("Order ID to modify (Pending only): ", 1, 99999));
if (!r || r->st != 0) { cout << "Not found or not Pending.\n";
 return;
 }
showPlaces(); int t = readInt("New destination no: ", 0, pc - 1);
if (t == r->from) { cout << "Destination same as pickup.\n"; return;
 }
   r->to = t; r->parcel = readStr("New parcel: ");
 cout << "Delivery updated.\n";
}
void menuDelete()
{
int id = readInt("Order ID to delete (Delivered / No Route only): ", 1, 99999); 
Delivery* r = srch(id);
if (!r || (r->st != 2 && r->st != 3)) { cout << "Not found or not finished.\n";
 return;
  }
root = rem(root, id); delRec(id); cout << "Record deleted.\n";
}
int main() {
const char* PL[] = {"Warehouse", "Main Gate", "PakAustria Uni", "Computing Sch", "Block C1", "SinoPak AI", "Central Lib", "Open Gym", "Volleyball Crt", "Football Gnd", "Boys Hostel 1", "Shamozai CB15", "Hospital"};
for (int i = 0; i < 13; i++) addPlace(PL[i]);
int E[][2] = {{0,1}, {1,2}, {2,3}, {3,4}, {4,5}, {5,6}, {6,7}, {7,8}, {3,9}, {9,11}, {11,10}, {10,1}, {11,8}, {6,12}};
for (int i = 0; i < 14; i++) addEdge(E[i][0], E[i][1]);
const char* MENU[] = {"1. Add Delivery Request", "2. Register Drone", "3. Find Route (BFS)", "4. Explore Network (DFS)", "5. Assign Drone and Deliver",
"6. Sort Deliveries", "7. Search Delivery by ID", "8. View Drone Status", "9. Complete Delivery", "10. View Deliveries", "11. Modify Delivery",
"12. Delete Delivery", "13. Add Location", "14. Add Route", "15. Show Locations", "0. Exit"};
int ch;
do {
cout << "\n===== SMART DRONE DELIVERY SYSTEM =====\n";
for (int i = 0; i < 16; i++) cout << MENU[i] << "\n";
ch = readInt("Choice: ", 0, 15); cout << "\n";
if (ch == 1) menuAdd();
else if (ch == 2) { if (addDrone(readStr("Drone name: "))) cout << "Drone D" << dn << " registered.\n"; else cout << "Fleet full.\n"; }
else if (ch == 3) menuRoute();
else if (ch == 4) menuDFS();
else if (ch == 5) menuAssign();
else if (ch == 6) menuSort();
else if (ch == 7) menuSearch();
else if (ch == 8) menuDrones();
else if (ch == 9) menuComplete();
else if (ch == 10) menuView();
else if (ch == 11) menuModify();
else if (ch == 12) menuDelete();
else if (ch == 13) cout << (addPlace(readStr("Location name: ")) ? "Added.\n" : "Not added.\n");
else if (ch == 14) { showPlaces(); int a = readInt("From no: ", 0, pc - 1), b = readInt("To no: ", 0, pc - 1); cout << (addEdge(a, b) ? "Route added.\n" : "Not added.\n"); }
else if (ch == 15) showPlaces();
} while (ch != 0);
return 0;
}