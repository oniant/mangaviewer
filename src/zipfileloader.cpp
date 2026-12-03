#include "zipfileloader.h"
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
        while (ar_parse_entry(m_archive)) {
            const char *cha = ar_entry_get_name(m_archive);
            if(cha != NULL) {
                QString name = QString::fromUtf8(cha);
                zippedFileNames.append(name);
                m_entry_offsets.append(ar_entry_get_offset(m_archive));
            }
            currentIndex++;
        }
    }
    return zippedFileNames;
}

int ZipFileLoader::open()
{
    if (isOpend)
        return 0;

    m_stream = nullptr;
    m_archive = nullptr;

#ifdef Q_OS_WIN
    m_stream = ar_open_file_w(reinterpret_cast<const wchar_t*>(zipFileName.utf16()));
#else
    m_stream = ar_open_file(zipFileName.toUtf8().constData());
#endif
    if (!m_stream) {
        qWarning() << "Failed to open archive file:" << zipFileName;
        return -1;
    }

    m_archive = ar_open_rar_archive(m_stream);

    if (!m_archive) {
        const bool deflatedOnly =
            zipFileName.endsWith(".epub", Qt::CaseInsensitive) ||
            zipFileName.endsWith(".xps",  Qt::CaseInsensitive);
        m_archive = ar_open_zip_archive(m_stream, deflatedOnly);
    }
    if (!m_archive)
        m_archive = ar_open_7z_archive(m_stream);
    if (!m_archive)
        m_archive = ar_open_tar_archive(m_stream);

    if (!m_archive) {
        qWarning() << "Unrecognized archive format:" << zipFileName;
        ar_close(m_stream);
        m_stream = nullptr;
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
        ar_close_archive(m_archive);
        ar_close(m_stream);
    }
    isOpend = false;
    return 0;
}

QByteArray ZipFileLoader::loadFile(QString zippedFileName)
{
    QByteArray data;
    int index = zippedFileNames.indexOf(zippedFileName);
    if(index < 0) return data;

    if(index < currentIndex)
    {
        if(!ar_parse_entry_at(m_archive, m_entry_offsets[index])) {
            qWarning() << "Failed to seek entry: " << zippedFileName;
            return data;
        }
        currentIndex = index + 1;
    } else {
        while (currentIndex <= index) {
            if(!ar_parse_entry(m_archive)) {
                return data;
            }
            currentIndex++;
        }
    }
    size_t size = ar_entry_get_size(m_archive);
    if(size == 0) {
        return data;
    }
    if(size > static_cast<size_t>(INT_MAX)) {
        qWarning() << "entry too large: " << size;
        return data;
    }

    data.resize(static_cast<int>(size));
    if(!ar_entry_uncompress(m_archive, data.data(), size)) {
        qWarning() << "Read error at entry: " << zippedFileName;
        data.clear();
    }
    return data;
}


QStringList ZipFileLoader::folderList()
{
    return QStringList();
}
