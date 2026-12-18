# Report Helper (Assignment 3 & 4) - M Usmanbadar, F24-0678

## Personalized Parameters (first page of both reports)
Roll No F24-0678 -> last two digits RR = 78, T = 7, U = 8

### Assignment 3
- Assigned system: U = 8 -> **Library Book Request System**
- N = 8 + (78 mod 5) = 8 + 3 = **11 records**
- IDs: 7801 ... 7811; VIP ID = 7899 (priority 1)
- Priority(k) = ((k x 10 + 7) mod 3) + 1
  k=1..11 -> 3,1,2,3,1,2,3,1,2,3,1
- (RR mod N) + 1 = (78 mod 11) + 1 = 1 + 1 = 2 -> **Existing SearchID = 7802**
- **MissingID = 7800**

### Assignment 4
- m = 11 + (78 mod 5) = **14**
- h(key) = (ASCII sum + 78) mod 14
- key_i = (78 + 13i) mod 100 -> **78, 91, 4, 17, 30, 43, 56, 69, 82, 95**
- Start = 78 mod 7 = **1**; Destination = (78+3) mod 7 = 81 mod 7 = **4**

## Assignment 3 - Explanations
**Equal priority handling:** On insertion the new node moves past every node whose priority is <= its own (`<=`, not `<`), so it is placed after all earlier nodes of the same priority. Earlier arrivals stay ahead, giving FIFO order within a priority level.

**Hand-drawn diagram (Part 5A):** after first four inserts (7801 P3, 7802 P1, 7803 P2, 7804 P3) the list is:
HEAD -> [7802,P1] -> [7803,P2] -> [7801,P3] -> [7804,P3] -> NULL
(Draw this by hand with pen, with next-pointers as arrows.)

**Reflection points (write in your own words, 6-8 lines):**
- Queues: printer/library request lines, call centres; priority queues: OS scheduling, hospital triage; deques: undo/redo, browser history, sliding window; linked lists: dynamic memory, playlists.
- Sorted linked list insertion must walk the list to find the position -> O(n); a binary heap sifts up only along tree height -> O(log n).

## Assignment 4 - Results from the program
- Collisions (chaining) = 2 (index 7: Main Bazaar + Public Library; index 12: DHQ Hospital + Sports Complex)
- Collisions (linear probing) = 3
- Comparison: chaining gave fewer collisions because colliding keys just join the chain at their own index, while linear probing pushes keys into neighbouring slots, which can block other keys (e.g. 8 was occupied by the displaced Library key, so Khalabat Park collided too).
- Load factor after deleting one key = 9 / 14 = 0.643
- BST: height = 6; min 4, max 95; key_5 = 43 found; after deleting root 78 the new root is 82 (inorder successor)
- Dijkstra from vertex 1 to vertex 4 = direct road, 2 km (with the sample distances)

**Hand-drawn BST (before deleting root):**
78 is root; left child 4; 4's right 17; 17's right 30; 30's right 43; 43's right 56; 56's right 69; 78's right child 91; 91's left 82, 91's right 95.

**Why min-heap in Dijkstra (3-4 lines):** Dijkstra repeatedly needs the unvisited vertex with the smallest tentative distance. A min-heap gives that in O(log V) instead of scanning all vertices in O(V), which makes the whole algorithm much faster on sparse graphs.

**Reflection facts:** hash tables -> dictionaries/caches, compilers' symbol tables, databases indexes, password storage; trees -> hierarchical data, fast O(log n) search when balanced, file systems, DB indexes; graphs -> roads as edges, shortest routes, traffic/maps; Dijkstra with adjacency list + binary heap = **O((V + E) log V)**.

## Things YOU must do yourself
1. Replace the sample road distances in `buildGraph()` (Assignment4.cpp) with real Google Maps driving distances, and take 3 Google Maps screenshots. Change location names if your home town is not Haripur.
2. Run the programs, take full-screen screenshots (editor + terminal + taskbar clock) for each part.
3. Draw the two hand-drawn diagrams, sign each report page, add your section, GitHub link.
4. Create the GitHub repos with several meaningful commits.
