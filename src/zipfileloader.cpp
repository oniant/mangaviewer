#include "zipfileloader.h"
#include "libarchive/archive.h"
#include "libarchive/archive_entry.h"
#include <QString>
#include <QTextCodec>
#include <QDebug>
ZipFileLoader::ZipFileLoader(QString zipFileName)
{
    this->zipFileName=zipFileName;
    currentIndex=0;
    isOpend=false;
}
ZipFileLoader::~ZipFileLoader()
{
    close();
}

bool ZipFileLoader::isZipFile(QString ext)
{
    return ext=="zip"||ext=="rar"||ext=="7z"
           ||ext=="cbz"||ext=="cbr"||ext=="cb7"
           ||ext=="bz2"||ext=="xz"||ext=="gz"
           ||ext=="tar"||ext=="tgz";
}

QStringList ZipFileLoader::fileList()
{
    if(zippedFileNames.isEmpty()) {
        archive_entry *entry;
        int r;
        while (true) {
            r= archive_read_next_header(m_archive, &entry);
            if(r == ARCHIVE_EOF) {
                qDebug() << "Reached end of archive (normal termination)";
                break; // 正常结束
            } else if(r == ARCHIVE_OK) {
                const char *cha = archive_entry_pathname_utf8(entry);
                QString name = QString::fromUtf8(cha);
                zippedFileNames.append(name);
                currentIndex++;
            } else {
                qDebug() << "Error: " << archive_error_string(m_archive);
                break;
            }
            archive_read_data_skip(m_archive);
        }
    }
    return zippedFileNames;
}

int ZipFileLoader::open()
{
    if(isOpend)
        return 0;
    m_archive = archive_read_new();
    archive_read_support_filter_all(m_archive);
    archive_read_support_format_all(m_archive);
#ifdef Q_OS_WIN
    int r = archive_read_open_filename_w(m_archive, reinterpret_cast<const wchar_t*>(zipFileName.utf16()), 8*1024*1024);
#else
    int r = archive_read_open_filename(m_archive, zipFileName.toUtf8().constData(), 8*1024*1024);
#endif
    if(r != ARCHIVE_OK) {
        qDebug() << "Error opening archive: " << archive_error_string(m_archive);
        return -1;
    }
    isOpend = true;
    return 0;
}
int ZipFileLoader::open(QString path)
{
    this->zipFileName=path;
    if(isOpend)
        close();
    return open();
}
int ZipFileLoader::close()
{
    if(isOpend) {
        int r = archive_read_free(m_archive);
        if(r != ARCHIVE_OK) {
            qDebug() << "Warning during cleanup: " << archive_error_string(m_archive);
            return -1;
        }
    }
    isOpend = false;
    return 0;
}

QByteArray ZipFileLoader::loadFile(QString zippedFileName)
{
    int index=zippedFileNames.indexOf(zippedFileName);
    if(currentIndex>index)
    {
        close();
        open();
        currentIndex=0;
    }
    archive_entry *entry;
    QByteArray data;
    while(true) {
        int r = archive_read_next_header(m_archive, &entry);
        if(r != ARCHIVE_OK) {
            qDebug() << "Error: " << archive_error_string(m_archive);
            return data;
        }
        currentIndex = currentIndex+1;
        if(currentIndex > index) {
            break;
        }
        archive_read_data_skip(m_archive);
    }

    la_int64_t size = archive_entry_size(entry);
    if(size <= 0) {
        archive_read_data_skip(m_archive);
        return data;
    }
    int r;
    const void* buff;
    size_t read_n;
    la_int64_t offset;
    while(true) {
        r = archive_read_data_block(m_archive, &buff, &read_n, &offset);
        if(r == ARCHIVE_EOF) break;
        if(r < ARCHIVE_OK) {
            qWarning() << "Read error:" << archive_error_string(m_archive);
            break;
        }
        data.append(static_cast<const char*>(buff), static_cast<int>(read_n));
    }
    return data;
}


QStringList ZipFileLoader::folderList()
{
    return QStringList();
}
