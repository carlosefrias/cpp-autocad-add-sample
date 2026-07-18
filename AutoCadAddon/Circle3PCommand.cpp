#include "Circle3PCommand.h"

#include <tchar.h>

#include <acedads.h>
#include <adscodes.h>
#include <acutads.h>
#include <acdb.h>
#include <dbapserv.h>
#include <dbmain.h>
#include <dbsymtb.h>
#include <dbents.h>
#include <gepnt3d.h>
#include <gevec3d.h>
#include <gearc3d.h>

namespace {

bool arePointsCollinear(const AcGePoint3d& pt1, const AcGePoint3d& pt2, const AcGePoint3d& pt3)
{
    const AcGeVector3d v1 = pt2 - pt1;
    const AcGeVector3d v2 = pt3 - pt1;
    const double refLen = v1.length() * v2.length();
    if (refLen < 1.0e-10)
        return true;

    return v1.crossProduct(v2).length() / refLen < 1.0e-6;
}

} // namespace

void CreateCircleThrough3Points()
{
    ads_point p1, p2, p3;

    if (acedGetPoint(nullptr, _T("\nSpecify first point on circle: "), p1) != RTNORM)
        return;
    if (acedGetPoint(p1, _T("\nSpecify second point on circle: "), p2) != RTNORM)
        return;
    if (acedGetPoint(p1, _T("\nSpecify third point on circle: "), p3) != RTNORM)
        return;

    const AcGePoint3d pt1(p1[0], p1[1], p1[2]);
    const AcGePoint3d pt2(p2[0], p2[1], p2[2]);
    const AcGePoint3d pt3(p3[0], p3[1], p3[2]);

    if (arePointsCollinear(pt1, pt2, pt3))
    {
        acutPrintf(_T("\nThe 3 points are collinear or coincident; no circle can be defined.\n"));
        return;
    }

    const AcGeCircArc3d circArc(pt1, pt2, pt3);

    AcDbCircle* pCircle = new AcDbCircle(circArc.center(), circArc.normal(), circArc.radius());

    AcDbBlockTable* pBlockTable = nullptr;
    if (acdbHostApplicationServices()->workingDatabase()->getSymbolTable(pBlockTable, AcDb::kForRead) != Acad::eOk)
    {
        delete pCircle;
        acutPrintf(_T("\nFailed to open the block table.\n"));
        return;
    }

    AcDbBlockTableRecord* pSpace = nullptr;
    const Acad::ErrorStatus esSpace = pBlockTable->getAt(ACDB_MODEL_SPACE, pSpace, AcDb::kForWrite);
    pBlockTable->close();

    if (esSpace != Acad::eOk)
    {
        delete pCircle;
        acutPrintf(_T("\nFailed to open model space for write.\n"));
        return;
    }

    AcDbObjectId newId;
    const Acad::ErrorStatus esAppend = pSpace->appendAcDbEntity(newId, pCircle);
    pSpace->close();

    if (esAppend != Acad::eOk)
    {
        delete pCircle;
        acutPrintf(_T("\nFailed to add the circle to the drawing.\n"));
        return;
    }

    pCircle->close();

    acutPrintf(_T("\nCircle created through the 3 specified points.\n"));
}
