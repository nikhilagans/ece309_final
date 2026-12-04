# Final Project Design Log
**Author:** Nikhil Agans · **P2 code used:** instructor reference · **P3 code used:** instructor reference
**Tools used:** I used ChatGPT to help understand the project specifications, explain topics and misunderstandings, and debug code.

## 1. LRU cache: why get and put are O(1)
The LRU cache uses an unordered map to find nodes and a doubly linked list to keep track of the order in which they were used. The head is the most recently used node, and the tail is the least recently used node.

When get() finds a middle node, it calls move_to_front(), which calls unlink() followed by push_front().

In unlink():

n->prev->next = n->next

n->next->prev = n->prev

n->prev = nullptr

n->next = nullptr

In push_front():

n->prev = nullptr

n->next = head_

head_->prev = n

head_ = n

When put() needs to evict a node, it selects the tail and calls unlink(). The previous node's next becomes nullptr, and tail_ becomes n->prev. Both pointers of the removed node are then set to nullptr. If there is only one node, both head_ and tail_ become nullptr. The removed node is erased from the map and deleted.

The new node is created with both pointers set to nullptr. The push_front() function sets its previous pointer to nullptr and its next pointer to the current head. If the list is not empty, the old head's previous pointer points to the new node. Otherwise, the tail points to the new node. Finally, the head points to the new node, and the node is added to the map.

Both get() and put() are O(1) on average because the unordered map provides expected constant-time operations, and the linked list only requires a fixed number of pointer changes. Neither function needs to loop through the entire cache.


## 2. Heap and top_k
The top_k() function uses a min-heap to store the k largest elements. When a new element is larger than the smallest element in the heap, it replaces that element.

Since the heap contains at most k elements, inserting or removing an element takes O(log k) time. Processing all n elements takes O(n log k), compared to O(n log n) for a full sort.

Using 100,000 integers with k = 10, top_k() took 15.3754 ms, while the full sort took 138.138 ms. The heap was approximately nine times faster.
## 3. BST height
I tested the BST by inserting IDs from 1 to 1000 in sequential order and then inserting the same IDs in shuffled order into a separate tree. The sequential tree had a height of 1000, while the shuffled tree had a height of 22.

When IDs are inserted sequentially, each new ID is greater than the previous one. This causes every new node to be inserted as a right child, making the tree behave like a linked list. In this case, find() has a worst-case time complexity of O(n) because it may need to go through every node to find an ID.

Shuffling the IDs creates a more balanced tree because nodes are inserted on both sides. A better long-term solution would be to use a self-balancing BST, such as an AVL tree, which uses rotations to maintain balance and guarantees O(log n) searching.

## 4. Three colors in DFS
In my DFS implementation, I use three colors to keep track of the nodes. White (0) means the node has not been visited, gray (1) means the node is currently being explored, and black (2) means the node and its dependencies have been fully explored.

Gray and black must be different because visiting a gray node means there is a cycle, while visiting a black node means that the node has already been processed.

For example, consider a graph with edges A to B, A to C, B to D, and C to D. Starting at A, DFS visits B and then D. After finishing that path, DFS visits C, which also leads to D. If every previously visited node were treated as a cycle, DFS would incorrectly report a cycle when reaching D again. Using three colors prevents this because D is black rather than gray.

## 5. Inverted index vs. linear scan

| documents | index (ms/query) | linear (ms/query) |
|---|---|---|
| 100       |0.0893723         |2.18368            |
| 1,000     |1.84431           |16.4393            |
| 5,000     |1.82719           |81.7542            |

Each measurement was averaged over 10 searches. The results show that indexed searching was faster than linear searching for all three document sizes. As the number of documents increased, the linear search took significantly longer because it had to go through every document. The indexed search only needed to look at documents associated with the query words.

The indexed search time decreased slightly between 1,000 and 5,000 documents, which could be due to variations in timing. Overall, the results show that using an inverted index is more efficient than searching through every document, especially as the number of documents increases.

## 6. Threat model
The default policy chain helps prevent unauthorized commands, dangerous argument patterns, and too many commands from being executed within a short period of time. It also requires user confirmation for certain commands before allowing them to run. However, the policy chain does not guarantee that every allowed command is safe. For example, python3 is on the allowlist, but Python code could still modify files or perform harmful operations if executed. The policy chain provides a layer of protection but is not a replacement for sandboxing or restricting system permissions.

## 7. What I would design differently
If I were to do this project again, I would use an AVL tree to prevent the BST from becoming unbalanced when IDs are inserted sequentially. I would also write additional tests while implementing each data structure to identify errors earlier.