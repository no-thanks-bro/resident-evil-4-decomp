/* r0_RailPan__13CameraControl: best 98.80%, order at 2 places.
   see r0_Pan. */

void CameraControl::r0_RailPan()
{
    _CAM_B_SPLINE* spline = &CamBSpline;
    _CAMERA_DATA* data = cut->data;
    CAMERA cam;

    switch (step) {
    case 0:
        Parametrize(data, spline);
        searchRail(spline, data, &aim, 0);
        calcSpline(spline, &cam, 0);
        cam.target = aim;
        point = cam.point;
        CamSmth.rate = smooth_tbl[1];
        CamSmth.flag |= 1;
        step++;
        break;
    case 1:
        searchRail(spline, data, &aim, 0);
        calcSpline(spline, &cam, 0);
        cam.target = aim;
        point = cam.point;
        break;
    }
}
