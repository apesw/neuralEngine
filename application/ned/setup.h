#ifndef SETUP_H
#define SETUP_H

#include "jsonparse.h"

class Setup {
public:
    struct models {
        
    };

    struct settings {
        QString modelsDir;
        QString trainDir;
        QString learnDir;
        QString researchDir;
        QString model="byte_model";

        int batchSize = 20;
        int delay = 100;
        
        bool initStartup = false;
    };

    settings data;

    void updateSettings(settings &data, QJsonObject &doc) {
        qDebug() << "This is a test." << data.modelsDir;
        data.modelsDir           = doc.value("modelsDir").toString();
        data.trainDir            = doc.value("trainDir").toString();
        data.learnDir            = doc.value("learnDir").toString();
        data.researchDir         = doc.value("researchDir").toString();
        data.model               = doc.value("model").toString();
        data.batchSize           = doc.value("batchSize").toInt();
        data.delay               = doc.value("delay").toInt();
        data.initStartup         = doc.value("initStartup").toBool(); 
    }
    bool saveSettings(const QString &filePath, settings &data) {
        QJsonObject obj;
        obj["modelsDir"]    = data.modelsDir;
        obj["trainDir"]     = data.trainDir;
        obj["learnDir"]     = data.learnDir;
        obj["researchDir"]  = data.researchDir;
        obj["model"]        = data.model;
        obj["delay"]        = data.delay;
        obj["batchSize"]    = data.batchSize;
        obj["initStartup"]  = data.initStartup;
        JsonParse::save(filePath, obj);
        return true;
    }
};
#endif