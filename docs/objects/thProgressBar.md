# thProgressBar

![thProgressBar](../images/thProgressBar.svg)

Determinate or marquee progress bar (`msctls_progress32`). Default range is 0–100.

```cpp
thProgressBar * bar = new thProgressBar(form, 10, 40);
bar->SetRange(0, 100);
bar->SetPosition(40);
```

| API | Description |
|---------|-----|
| `SetRange(min, max)` | Range; default 0–100 |
| `GetMin()` / `GetMax()` | Current range ends |
| `SetPosition(n)` / `GetPosition()` | Determinate fill |
| `SetMarquee(on)` / `GetMarquee()` | Indeterminate animation |
