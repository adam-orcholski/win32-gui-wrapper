# thTrackBar

![thTrackBar](../images/thTrackBar.svg)

Horizontal slider (`msctls_trackbar32`). Default range is 0–100. `OnChange` fires on `WM_HSCROLL`.

```cpp
thTrackBar * bar = new thTrackBar(form, 10, 80);
bar->SetRange(0, 100);
bar->SetPosition(40);
bar->OnChange = onChange;
```

| API | Description |
|---------|-----|
| `SetRange(min, max)` | Range; default 0–100 |
| `GetMin()` / `GetMax()` | Current range ends |
| `SetPosition(n)` / `GetPosition()` | Thumb position |
| `OnChange` | Thumb moved |
