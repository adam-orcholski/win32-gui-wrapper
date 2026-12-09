# thGroupBox

![thGroupBox](../images/thGroupBox.svg)

Captioned frame. It is a visual grouping only, not a container. Parent child controls to the form and place them on the frame.

```cpp
thGroupBox * group = new thGroupBox(form, 10, 10);
group->Text = L"Options";
thCheckBox * a = new thCheckBox(form, 20, 30);
```

| You use | How |
|---------|-----|
| `Text` | Frame caption |
| `Width` / `Height` | Frame size |
