/* getAttachCamera__13CameraControlP6cModel: best 93.75%.
   as getAttachModel. */

ATTACH_CAMERA* CameraControl::getAttachCamera(cModel* model)
{
    int i;

    if (model == NULL) {
        for (i = 0; i < ATTACH_MAX; i++) {
            if (attach_model[i]) {
                return attach_camera[i];
            }
        }
        return NULL;
    }
    for (i = 0; i < ATTACH_MAX; i++) {
        if (model == attach_model[i]) {
            return attach_camera[i];
        }
    }
    return NULL;
}
