#pragma once
#include <QList>
#include "doc/kdenlivedoc.h"
#include "kdenlivesettings.h"


namespace PreviewScaleHelper {

    inline int minScalingPercentage(int frameHeight) {
        if (frameHeight > 270) 
            return (270 * 100 + frameHeight - 1) / frameHeight;
        return 100;
    }

    inline QList<int> softSnapValues(int frameHeight) {
        QList<int> resolutions = {1080, 720, 540, 480, 360};
        QList<int> availableSnaps = {};
        const int minPct = minScalingPercentage(frameHeight);
        for (const auto &res : resolutions) {
            auto item = (res * 100 + frameHeight - 1) / frameHeight;
            if (item < 100 && item >= minPct)
                availableSnaps << item;
        }
        return availableSnaps;
    }

    inline void setPreviewScale(int newPercentage) {
        if (KdenliveDoc *doc = pCore->currentDoc()) {
            const QString valueStr = QString::number(newPercentage);
            if (doc->getDocumentProperty(QStringLiteral("previewscaling")) == valueStr) return;
            doc->setDocumentProperty(QStringLiteral("previewscaling"), valueStr);
            doc->setModified(true);
        }
    }

    inline QString getPreviewScaling() {
        KdenliveDoc *doc = pCore->currentDoc();
        if (!doc) return QString::number(KdenliveSettings::previewScaling());
        const QString value = doc->getDocumentProperty(QStringLiteral("previewscaling"));
        return value.isEmpty() ? QString::number(KdenliveSettings::previewScaling()) : value;
    }
}