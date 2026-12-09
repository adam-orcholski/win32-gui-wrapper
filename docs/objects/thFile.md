# thFile

![thFile](../images/thFile.svg)

File helper, often with `thOpenDialog::FileName`.

```cpp
thFile file(path, thFile::DesiredAccess::generic_read,
            thFile::CreationDisposition::open_existing);
```

| You use | How |
|---------|-----|
| `Open` / `Read` / `Write` / `Close` | I/O |
| `GetFileName` / `GetFilePath` | Path parts |
