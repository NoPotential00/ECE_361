# Removal examples

Starting with 27, 14, 35, 10, 19, 31, 42 in insertion order:

After removing **10**, a leaf:

```text
       27
      /  \
    14    35
      \   / \
      19 31 42
```

After removing **14**, which has one child (19):

```text
       27
      /  \
    19    35
          / \
         31 42
```

After removing **27**, which has two children, its inorder successor 31 replaces it:

```text
       31
      /  \
    19    35
            \
            42
```
