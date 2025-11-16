// Starting with the AVL tree containing the nodes 10, 5, 15, 3, and 7, inserting the new value 12 places it in the right subtree of 10 and then as the left child of 15, giving the structure: 10 as root, with left child 5 (children 3 and 7) and right child 15 (left child 12). After insertion, we compute the balance factors (BF = height(left) − height(right)) for each node: leaves 3, 7, and 12 all have BF = 0; node 5 has BF = 0 (both subtrees of height 1); node 15 has BF = 1 (left height 1, right height 0); and root 10 has BF = 0 (both subtrees of height 2). Since all balance factors are within the valid range −1, 0, or 1, the tree remains balanced and no rotations are needed. The height of the final AVL tree is 3, and the final balanced structure is:
//      10
       /  \
//    5    15
     / \   /
//  3   7 12
