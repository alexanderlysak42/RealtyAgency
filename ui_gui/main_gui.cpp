#include <QApplication>
#include <QDir>

#include "core/app/AppContext.h"
#include "core/storage/DemandsRepository.h"
#include "core/storage/RegionsRepository.h"
#include "core/storage/DistrictsRepository.h"
#include "core/storage/OffersRepository.h"
#include "core/storage/RealEstatesRepository.h"
#include "core/storage/TerritorialCommunitiesRepository.h"
#include "core/storage/SettlementsRepository.h"
#include "ui_gui/MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    const QString exeDir = QApplication::applicationDirPath();
    const QString dataDir = QDir(exeDir).filePath("data");
    QDir().mkpath(dataDir);

    const AppContext ctx{ AppConfig{dataDir} };
    const RegionsRepository regionsRepo(ctx.config());
    const DistrictsRepository districtsRepo(ctx.config());
    const TerritorialCommunitiesRepository territorialCommunitiesRepo(ctx.config());
    const SettlementsRepository settlementsRepo(ctx.config());
    const RealEstatesRepository realEstatesRepo(ctx.config());
    const OffersRepository offersRepo(ctx.config());
    const DemandsRepository demandsRepo(ctx.config());

    MainWindow w(
        regionsRepo,
        districtsRepo,
        territorialCommunitiesRepo,
        settlementsRepo,
        realEstatesRepo,
        offersRepo,
        demandsRepo
    );
    w.showMaximized(); // на весь экран

    return app.exec();
}