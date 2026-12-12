# thFile

![thFile](../images/thFile.svg)

File helper, often with `thOpenDialog::FileName`.

```cpp
thFile file(path, thFile::DesiredAccess::generic_read,
            thFile::CreationDisposition::open_existing);
uint8_t buf[256];
size_t n = 0;
file.Read(buf, sizeof(buf), n);
```

| API | Description |
|---------|-----|
| `Open` / `Read` / `Write` / `Close` | I/O |
| `GetFileName` / `GetFilePath` | Path parts |
