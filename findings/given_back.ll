; What LLVM 20.1.8's code generator makes of an array of variable length that's read just before its place on the stack is given back:
;   llc -O0 -relocation-model=pic -filetype=obj given_back.ll -o g.o && cc g.o -o g && ./g
; prints eff548dbd468c903, and with -O1 or -O2 it's f3ad5adb2f448408. In `f0` the block `b5` reads %v146 from the first array, gives its place back, and
; makes a second one there. The pass "machine-sink" moves the read into the last block, where the second has been written. See FINDINGS.md.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.str.1 = private unnamed_addr constant [6 x i8] c"%llx\0A\00", align 1
@sum = internal unnamed_addr global i64 5381, align 8

; Function Attrs: nofree nounwind
declare noundef i32 @printf(ptr nocapture noundef readonly, ...) local_unnamed_addr #0

; Function Attrs: nofree noinline norecurse nosync nounwind uwtable
define internal fastcc void @f0(i64 range(i64 15, 4404538329) %p3, i64 range(i64 14, 5276500712) %p4) unnamed_addr #1 {
b1:
  %v35 = urem i64 %p4, 5
  %0 = trunc nuw nsw i64 %v35 to i32
  %v37 = add nuw nsw i32 %0, 2
  %v42 = add nuw nsw i32 %0, 3
  %1 = shl nuw nsw i32 %v42, 2
  %v45 = zext nneg i32 %1 to i64
  %narrow = mul nuw nsw i32 %1, %v37
  %v53 = zext nneg i32 %narrow to i64
  %v56 = tail call ptr @llvm.stacksave.p0()
  %v62 = alloca i8, i64 %v53, align 16
  %wide.trip.count26 = zext nneg i32 %v37 to i64
  %2 = and i32 %v42, 7
  %xtraiter = zext nneg i32 %2 to i64
  %lcmp.mod.not = icmp eq i32 %2, 0
  br label %b6.preheader

b6.preheader:                                     ; preds = %b1, %b4
  %indvars.iv22 = phi i64 [ 0, %b1 ], [ %indvars.iv.next23, %b4 ]
  %v96 = mul nuw nsw i64 %indvars.iv22, %v45
  %v97 = getelementptr i8, ptr %v62, i64 %v96
  br i1 %lcmp.mod.not, label %b4, label %b7.epil

b7.epil:                                          ; preds = %b6.preheader, %b7.epil
  %indvars.iv.epil = phi i64 [ %indvars.iv.next.epil, %b7.epil ], [ 0, %b6.preheader ]
  %epil.iter = phi i64 [ %epil.iter.next, %b7.epil ], [ 0, %b6.preheader ]
  %v101.epil = getelementptr [4 x i8], ptr %v97, i64 %indvars.iv.epil
  store i32 1, ptr %v101.epil, align 4
  %indvars.iv.next.epil = add nuw nsw i64 %indvars.iv.epil, 1
  %epil.iter.next = add i64 %epil.iter, 1
  %epil.iter.cmp.not = icmp eq i64 %epil.iter.next, %xtraiter
  br i1 %epil.iter.cmp.not, label %b4, label %b7.epil

b4:                                               ; preds = %b7.epil, %b6.preheader
  %indvars.iv.next23 = add nuw nsw i64 %indvars.iv22, 1
  %exitcond27.not = icmp eq i64 %indvars.iv.next23, %wide.trip.count26
  br i1 %exitcond27.not, label %b5, label %b6.preheader

b5:                                               ; preds = %b4
  %v136 = getelementptr i8, ptr %v62, i64 %v45
  %v145 = getelementptr i8, ptr %v136, i64 4
  %v146 = load i32, ptr %v145, align 4
  call void @llvm.stackrestore.p0(ptr %v56)
  %v166 = urem i64 %p3, 5
  %v167 = trunc nuw nsw i64 %v166 to i32
  %v168 = add nuw nsw i32 %v167, 2
  %v172 = zext nneg i32 %v168 to i64
  %v174 = shl nuw nsw i64 %v172, 2
  %v183 = alloca i8, i64 %v174, align 16
  %wide.trip.count32 = zext nneg i32 %v168 to i64
  %xtraiter1 = and i64 %wide.trip.count32, 3
  %3 = icmp samesign ult i64 %v166, 2
  br i1 %3, label %b13.unr-lcssa, label %b5.new

b5.new:                                           ; preds = %b5
  %unroll_iter4 = and i64 %wide.trip.count32, 12
  br label %b11

b11:                                              ; preds = %b11, %b5.new
  %indvars.iv28 = phi i64 [ 0, %b5.new ], [ %indvars.iv.next29.3, %b11 ]
  %niter5 = phi i64 [ 0, %b5.new ], [ %niter5.next.3, %b11 ]
  %4 = trunc nuw nsw i64 %indvars.iv28 to i32
  %v200 = mul i32 %4, 7
  %v209 = getelementptr [4 x i8], ptr %v183, i64 %indvars.iv28
  store i32 %v200, ptr %v209, align 16
  %indvars.iv.next29 = or disjoint i64 %indvars.iv28, 1
  %5 = trunc nuw nsw i64 %indvars.iv.next29 to i32
  %v200.1 = mul i32 %5, 7
  %v209.1 = getelementptr [4 x i8], ptr %v183, i64 %indvars.iv.next29
  store i32 %v200.1, ptr %v209.1, align 4
  %indvars.iv.next29.1 = or disjoint i64 %indvars.iv28, 2
  %6 = trunc nuw nsw i64 %indvars.iv.next29.1 to i32
  %v200.2 = mul i32 %6, 7
  %v209.2 = getelementptr [4 x i8], ptr %v183, i64 %indvars.iv.next29.1
  store i32 %v200.2, ptr %v209.2, align 8
  %indvars.iv.next29.2 = or disjoint i64 %indvars.iv28, 3
  %7 = trunc nuw nsw i64 %indvars.iv.next29.2 to i32
  %v200.3 = mul i32 %7, 7
  %v209.3 = getelementptr [4 x i8], ptr %v183, i64 %indvars.iv.next29.2
  store i32 %v200.3, ptr %v209.3, align 4
  %indvars.iv.next29.3 = add nuw nsw i64 %indvars.iv28, 4
  %niter5.next.3 = add i64 %niter5, 4
  %niter5.ncmp.3 = icmp eq i64 %niter5.next.3, %unroll_iter4
  br i1 %niter5.ncmp.3, label %b13.unr-lcssa, label %b11

b13.unr-lcssa:                                    ; preds = %b11, %b5
  %indvars.iv28.unr = phi i64 [ 0, %b5 ], [ %indvars.iv.next29.3, %b11 ]
  %lcmp.mod3.not = icmp eq i64 %xtraiter1, 0
  br i1 %lcmp.mod3.not, label %b13, label %b11.epil

b11.epil:                                         ; preds = %b13.unr-lcssa, %b11.epil
  %indvars.iv28.epil = phi i64 [ %indvars.iv.next29.epil, %b11.epil ], [ %indvars.iv28.unr, %b13.unr-lcssa ]
  %epil.iter2 = phi i64 [ %epil.iter2.next, %b11.epil ], [ 0, %b13.unr-lcssa ]
  %8 = trunc nuw nsw i64 %indvars.iv28.epil to i32
  %v200.epil = mul i32 %8, 7
  %v209.epil = getelementptr [4 x i8], ptr %v183, i64 %indvars.iv28.epil
  store i32 %v200.epil, ptr %v209.epil, align 4
  %indvars.iv.next29.epil = add nuw nsw i64 %indvars.iv28.epil, 1
  %epil.iter2.next = add i64 %epil.iter2, 1
  %epil.iter2.cmp.not = icmp eq i64 %epil.iter2.next, %xtraiter1
  br i1 %epil.iter2.cmp.not, label %b13, label %b11.epil

b13:                                              ; preds = %b11.epil, %b13.unr-lcssa
  %v147 = sext i32 %v146 to i64
  %v149 = or disjoint i64 %v45, 1
  %v152 = add nsw i64 %v149, %v147
  %v226 = urem i64 %v152, %v172
  %v227 = getelementptr [4 x i8], ptr %v183, i64 %v226
  %v228 = load i32, ptr %v227, align 4
  %v229 = sext i32 %v228 to i64
  %v232 = or disjoint i64 %v174, 1
  %v234 = add nsw i64 %v232, %v229
  %v5.i = load i64, ptr @sum, align 8
  %v8.i = xor i64 %v234, %v5.i
  %v10.i = mul i64 %v8.i, 1099511628211
  %v17.i = lshr i64 %v10.i, 29
  %v20.i = xor i64 %v17.i, %v10.i
  store i64 %v20.i, ptr @sum, align 8
  ret void
}

; Function Attrs: nofree nounwind uwtable
define dso_local noundef i32 @main() local_unnamed_addr #2 {
b1:
  tail call fastcc void @f0(i64 15, i64 14)
  %v5.i.i = load i64, ptr @sum, align 8
  %v8.i.i = xor i64 %v5.i.i, 1
  %v10.i.i = mul i64 %v8.i.i, 1099511628211
  %v17.i.i = lshr i64 %v10.i.i, 29
  %v20.i.i = xor i64 %v17.i.i, %v10.i.i
  store i64 %v20.i.i, ptr @sum, align 8
  tail call fastcc void @f0(i64 4404538328, i64 5276500711)
  %v5.i1.i = load i64, ptr @sum, align 8
  %v8.i2.i = xor i64 %v5.i1.i, 1
  %v10.i3.i = mul i64 %v8.i2.i, 1099511628211
  %v17.i4.i = lshr i64 %v10.i3.i, 29
  %v20.i5.i = xor i64 %v17.i4.i, %v10.i3.i
  store i64 %v20.i5.i, ptr @sum, align 8
  %v7 = tail call i32 (ptr, ...) @printf(ptr nonnull dereferenceable(1) @.str.1, i64 %v20.i5.i)
  ret i32 0
}

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn
declare void @llvm.stackrestore.p0(ptr) #3

; Function Attrs: mustprogress nocallback nofree nosync nounwind willreturn
declare ptr @llvm.stacksave.p0() #3

attributes #0 = { nofree nounwind }
attributes #1 = { nofree noinline norecurse nosync nounwind uwtable "no-trapping-math"="true" "target-cpu"="x86-64" }
attributes #2 = { nofree nounwind uwtable "no-trapping-math"="true" "target-cpu"="x86-64" }
attributes #3 = { mustprogress nocallback nofree nosync nounwind willreturn }
