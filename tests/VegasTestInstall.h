#pragma once

#include "io/SamplePaths.h"

#include <QDir>
#include <QFileInfo>
#include <QProcessEnvironment>
#include <QString>

namespace openvegas::test {

// Prefer an explicitly pinned installation (set by CI) over a copied SAMPLES tree.
// Never silently fall back to another VEGAS version when the pinned root is missing.
inline QString vegasPro22Root()
{
    const QString configured = qEnvironmentVariable("OPENVEGAS_TEST_VEGAS_ROOT").trimmed();
    if (!configured.isEmpty()) {
        return QDir::cleanPath(QDir::fromNativeSeparators(configured));
    }

#if defined(Q_OS_WIN)
    const QString programFiles = qEnvironmentVariable("ProgramFiles");
    if (!programFiles.isEmpty()) {
        const QString root = QDir(programFiles).filePath(QStringLiteral("VEGAS/VEGAS Pro 22.0"));
        if (QFileInfo::exists(QDir(root).filePath(QStringLiteral("vegas220.exe")))) {
            return QDir(root).absolutePath();
        }
    }
#endif

    const QString legacy =
        SamplePaths::resolveProjectPath(QStringLiteral("SAMPLES/VEGAS-PRO-22-PROGRAM-FILES"));
    return QDir(legacy).exists() ? QDir(legacy).absolutePath() : QString();
}

inline bool hasVegasPro22Ofx(const QString &root)
{
    return !root.isEmpty() && QDir(QDir(root).filePath(QStringLiteral("OFX Video Plug-Ins"))).exists();
}

} // namespace openvegas::test
