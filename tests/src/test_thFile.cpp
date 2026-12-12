#include "check.h"

#include "thFile.h"

#include <array>
#include <cstdio>
#include <string>
#include <vector>

namespace
{
    thString makeTempPath()
    {
        wchar_t dir[ MAX_PATH]{};
        const DWORD n = GetTempPathW( MAX_PATH, dir);
        CHECK( n > 0 && n < MAX_PATH);

        wchar_t path[ MAX_PATH]{};
        const UINT unique = GetTempFileNameW( dir, L"wgt", 0, path);
        CHECK( unique != 0);
        return path;
    }
}

void test_thFile()
{
    {
        thFile missing(
            TEXT( "Z:\\win32-gui-wrapper\\this-path-should-not-exist\\missing.bin"),
            thFile::DesiredAccess::generic_read,
            thFile::CreationDisposition::open_existing);
        CHECK( missing.IsOpen() == false);
    }

    const thString path = makeTempPath();
    const std::array< uint8_t, 8> payload{ 0x01, 0x02, 0x03, 0x04, 0xAA, 0xBB, 0xCC, 0xDD };

    {
        thFile out( path, thFile::DesiredAccess::generic_write, thFile::CreationDisposition::create_always);
        CHECK( out.IsOpen());
        CHECK( out.Write( const_cast< uint8_t *>( payload.data()), payload.size()));
        CHECK( out.GetFileSize() == payload.size());
        out.Close();
        CHECK( out.IsOpen() == false);
        out.Close();
    }

    {
        thFile in( path, thFile::DesiredAccess::generic_read, thFile::CreationDisposition::open_existing);
        CHECK( in.IsOpen());
        CHECK( in.GetFileSize() == payload.size());

        std::vector< uint8_t> buffer( payload.size(), 0);
        size_t bytesRead = 0;
        CHECK( in.Read( buffer.data(), buffer.size(), bytesRead));
        CHECK( bytesRead == payload.size());
        CHECK( buffer == std::vector< uint8_t>( payload.begin(), payload.end()));
        CHECK( in.GetFileName().size() > 0);
        in.Close();
        CHECK( in.IsOpen() == false);
    }

    DeleteFile( path.c_str());
}
