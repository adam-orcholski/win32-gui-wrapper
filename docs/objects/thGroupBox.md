# thGroupBox

![thGroupBox](../images/thGroupBox.svg)

Captioned frame. It is a visual grouping only, not a container. Parent child controls to the form and place them on the frame.

```cpp
thGroupBox * group = new thGroupBox(form, 10, 10);
group->Text = L"Options";
group->Width = 200;
group->Height = 80;
thCheckBox * a = new thCheckBox(form, 20, 30); // parent is the form
a->Text = L"Enable";
```

| API | Description |
|---------|-----|
| `Text` | Frame caption |
| `Width` / `Height` | Frame size |
