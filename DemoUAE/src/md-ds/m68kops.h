/* DemoScout: los indicadores los calcula el propio 68020. GPL v2. */
#ifndef DS_M68KOPS_H
#define DS_M68KOPS_H
#define ds_tst(r,l,v) __asm("tst." #l " %1\n\tmove.w %%ccr,%0":"=dm"((r)->ccrflags.cznv):"dm"(v):"cc")
#define ds_op(r,o,l,v,a,b) do{__asm(o "." #l " %3,%1\n\tmove.w %%ccr,%0":"=dm"((r)->ccrflags.cznv),"=&d"(v):"1"(a),"dmi"(b):"cc");COPY_CARRY(&(r)->ccrflags);}while(0)
#define optflag_testl(r,v) ds_tst(r,l,v)
#define optflag_testw(r,v) ds_tst(r,w,v)
#define optflag_testb(r,v) ds_tst(r,b,v)
#define optflag_addl(r,v,s,d) ds_op(r,"add",l,v,s,d)
#define optflag_addw(r,v,s,d) ds_op(r,"add",w,v,s,d)
#define optflag_addb(r,v,s,d) ds_op(r,"add",b,v,s,d)
#define optflag_subl(r,v,s,d) ds_op(r,"sub",l,v,d,s)
#define optflag_subw(r,v,s,d) ds_op(r,"sub",w,v,d,s)
#define optflag_subb(r,v,s,d) ds_op(r,"sub",b,v,d,s)
#define ds_cmp(r,l,s,d) __asm("cmp." #l " %1,%2\n\tmove.w %%ccr,%0":"=dm"((r)->ccrflags.cznv):"dmi"(s),"d"(d):"cc")
#define optflag_cmpl(r,s,d) ds_cmp(r,l,s,d)
#define optflag_cmpw(r,s,d) ds_cmp(r,w,s,d)
#define optflag_cmpb(r,s,d) ds_cmp(r,b,s,d)
#endif
