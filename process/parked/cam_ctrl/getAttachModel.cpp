/* getAttachModel__13CameraControlP6cModel: best 96.55%, one jr too many.
   the last `return NULL` and the return of the first loop share their `jr`. */

/* The model itself when it has a camera; NULL asks for any. */
cModel* CameraControl::getAttachModel(cModel* model)
{
    int i;

    if (model == NULL) {
        for (i = 0; i < ATTACH_MAX; i++) {
            if (attach_model[i]) {
                return attach_model[i];
            }
        }
        return NULL;
    }
    for (i = 0; i < ATTACH_MAX; i++) {
        if (model == attach_model[i]) {
            return model;
        }
    }
    return NULL;
}
