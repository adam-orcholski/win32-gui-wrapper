# thStringGrid

![thStringGrid](../images/thStringGrid.svg)

SimpleGrid wrapper. Constructor hard-codes 4×16 cells and turns editing off. No cell get/set on the C++ API yet.

```cpp
thStringGrid * grid = new thStringGrid(form, 10, 10);
grid->Width = 300;
grid->Height = 200;
```

| You use | How |
|---------|-----|
| size / `Text` | Inherited window only |
