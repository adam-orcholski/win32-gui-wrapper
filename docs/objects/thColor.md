# thColor

![thColor](../images/thColor.svg)

RGB color used by `thColorDialog` and `thFontDialog`.

```cpp
thColor c = thColor::FromRgb(204, 0, 0);
int r = c.R();
```

| API | Description |
|---------|-----|
| `FromRgb(r, g, b)` | Build from 0–255 channels |
| `R()` / `G()` / `B()` | Channels |
| `Native()` | Underlying `COLORREF` |
