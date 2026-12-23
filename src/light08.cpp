/* A spot light that follows a part of an enemy. */
#include "light08.h"
#include "em.h"

struct LIGHT08_WORK {
    u8 type;
    u8 em_id;
    u8 parts_no;
};

cLight08::cLight08()
{
}

/* A spot light that follows a part of an enemy. */
void Light08_Move(cLight* light)
{
    LIGHT08_WORK* work = (LIGHT08_WORK*)light->work;

    if (work->type == 0) {
        cEm* em = EmMgr.getEmPtr(work->em_id, NULL);
        if (em) {
            cParts* parts = em->getPartsPtr(work->parts_no);
            if (parts) {
                light->setSpotTarget(parts->world);
            }
        }
    }
}
