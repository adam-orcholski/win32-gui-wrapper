# thTooltip

![thTooltip](../images/thTooltip.svg)

Hover text for any window. The tooltip object must remain alive while tools reference it.

```cpp
thTooltip * tip = new thTooltip(form);
tip->AddTool(button, L"Saves the file");
```

| API | Description |
|---------|-----|
| `AddTool(window, text)` | Show this text when the mouse rests on `window` |
| `SetText(window, text)` | Change an existing tip |
| `GetText(window)` | Current tip text |
| `RemoveTool(window)` | Drop the tool |
