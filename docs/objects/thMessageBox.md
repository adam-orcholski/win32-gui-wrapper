# thMessageBox

![thMessageBox](../images/thMessageBox.svg)

Modal `MessageBoxW`. Static `Show`; no HWND wrapper.

```cpp
thMessageBox::eResult r = thMessageBox::Show(
    form, L"Save changes?", L"Confirm", thMessageBox::eButtons::yesNo);
```

| API | Description |
|---------|-----|
| `Show(parent, text, caption, buttons)` | Modal; returns `eResult` |
| `eButtons` | `ok`, `okCancel`, `yesNo`, `yesNoCancel`, `retryCancel`, `abortRetryIgnore` |
| `eResult` | `ok`, `cancel`, `yes`, `no`, `abort`, `retry`, `ignore` |
