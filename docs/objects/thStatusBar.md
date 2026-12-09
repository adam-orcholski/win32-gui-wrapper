# thStatusBar

![thStatusBar](../images/thStatusBar.svg)

Bottom bar with parts and a size grip. Anchors to the form bottom.

```cpp
thStatusBar * bar = new thStatusBar(form);
bar->SetParts({160, -1});
bar->SetText(0, L"Ready");
bar->SetText(1, L"Ln 1");
```

| API | Description |
|---------|-----|
| `SetParts({edges})` | Part right edges; last is usually `-1` |
| `GetPartCount()` | Number of parts |
| `SetText(part, text)` / `GetText(part)` | Part caption |
