extern int D_80039C1C;
extern int D_80039C3C;
extern int D_80039C40;

void StSetMask(int arg0, int arg1, int arg2)
{
    D_80039C40 = arg0;
    D_80039C1C = arg1;
    D_80039C3C = arg2;
}
