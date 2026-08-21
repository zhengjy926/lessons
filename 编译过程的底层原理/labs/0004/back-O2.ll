; ModuleID = 'back.c'
source_filename = "back.c"
target datalayout = "e-m:e-p:32:32-Fi8-i64:64-v128:64:128-a:0:32-n32-S64"
target triple = "thumbv7em-unknown-none-eabi"

; Function Attrs: mustprogress nofree norecurse nosync nounwind willreturn memory(none)
define dso_local i32 @add5(i32 noundef %0, i32 noundef %1, i32 noundef %2, i32 noundef %3, i32 noundef %4) local_unnamed_addr #0 {
  %6 = add nsw i32 %1, %0
  %7 = add nsw i32 %6, %2
  %8 = add nsw i32 %7, %3
  %9 = add nsw i32 %8, %4
  ret i32 %9
}

; Function Attrs: mustprogress nofree norecurse nosync nounwind willreturn memory(none)
define dso_local range(i32 10, 7) i32 @caller(i32 noundef %0) local_unnamed_addr #0 {
  %2 = shl i32 %0, 2
  %3 = add i32 %2, 10
  ret i32 %3
}

; Function Attrs: nofree norecurse nosync nounwind memory(none)
define dso_local i32 @fact_tail(i32 noundef %0, i32 noundef %1) local_unnamed_addr #1 {
  %3 = icmp eq i32 %0, 0
  br i1 %3, label %35, label %4

4:                                                ; preds = %2
  %5 = and i32 %0, 3
  %6 = icmp eq i32 %5, 0
  br i1 %6, label %18, label %7

7:                                                ; preds = %4
  %8 = add i32 %0, -1
  %9 = mul i32 %1, %0
  %10 = icmp eq i32 %5, 1
  br i1 %10, label %18, label %11

11:                                               ; preds = %7
  %12 = add i32 %0, -2
  %13 = mul i32 %9, %8
  %14 = icmp eq i32 %5, 2
  br i1 %14, label %18, label %15

15:                                               ; preds = %11
  %16 = add i32 %0, -3
  %17 = mul i32 %13, %12
  br label %18

18:                                               ; preds = %7, %11, %15, %4
  %19 = phi i32 [ poison, %4 ], [ %9, %7 ], [ %13, %11 ], [ %17, %15 ]
  %20 = phi i32 [ %1, %4 ], [ %9, %7 ], [ %13, %11 ], [ %17, %15 ]
  %21 = phi i32 [ %0, %4 ], [ %8, %7 ], [ %12, %11 ], [ %16, %15 ]
  %22 = icmp ult i32 %0, 4
  br i1 %22, label %35, label %23

23:                                               ; preds = %18, %23
  %24 = phi i32 [ %33, %23 ], [ %20, %18 ]
  %25 = phi i32 [ %32, %23 ], [ %21, %18 ]
  %26 = add i32 %25, -1
  %27 = mul i32 %24, %25
  %28 = add i32 %25, -2
  %29 = mul i32 %27, %26
  %30 = add i32 %25, -3
  %31 = mul i32 %29, %28
  %32 = add i32 %25, -4
  %33 = mul i32 %31, %30
  %34 = icmp eq i32 %32, 0
  br i1 %34, label %35, label %23

35:                                               ; preds = %18, %23, %2
  %36 = phi i32 [ %1, %2 ], [ %19, %18 ], [ %33, %23 ]
  ret i32 %36
}

attributes #0 = { mustprogress nofree norecurse nosync nounwind willreturn memory(none) "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="cortex-m4" "target-features"="+armv7e-m,+dsp,+fp16,+hwdiv,+thumb-mode,+vfp2sp,+vfp3d16sp,+vfp4d16sp,-aes,-bf16,-cdecp0,-cdecp1,-cdecp2,-cdecp3,-cdecp4,-cdecp5,-cdecp6,-cdecp7,-crc,-crypto,-d32,-dotprod,-fp-armv8,-fp-armv8d16,-fp-armv8d16sp,-fp-armv8sp,-fp16fml,-fp64,-fullfp16,-hwdiv-arm,-i8mm,-lob,-mve,-mve.fp,-neon,-pacbti,-ras,-sb,-sha2,-vfp2,-vfp3,-vfp3d16,-vfp3sp,-vfp4,-vfp4d16,-vfp4sp" }
attributes #1 = { nofree norecurse nosync nounwind memory(none) "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="cortex-m4" "target-features"="+armv7e-m,+dsp,+fp16,+hwdiv,+thumb-mode,+vfp2sp,+vfp3d16sp,+vfp4d16sp,-aes,-bf16,-cdecp0,-cdecp1,-cdecp2,-cdecp3,-cdecp4,-cdecp5,-cdecp6,-cdecp7,-crc,-crypto,-d32,-dotprod,-fp-armv8,-fp-armv8d16,-fp-armv8d16sp,-fp-armv8sp,-fp16fml,-fp64,-fullfp16,-hwdiv-arm,-i8mm,-lob,-mve,-mve.fp,-neon,-pacbti,-ras,-sb,-sha2,-vfp2,-vfp3,-vfp3d16,-vfp3sp,-vfp4,-vfp4d16,-vfp4sp" }

!llvm.module.flags = !{!0, !1}
!llvm.ident = !{!2}
!llvm.errno.tbaa = !{!3}

!0 = !{i32 1, !"wchar_size", i32 4}
!1 = !{i32 1, !"min_enum_size", i32 4}
!2 = !{!"clang version 22.1.0 (https://github.com/llvm/llvm-project 4434dabb69916856b824f68a64b029c67175e532)"}
!3 = !{!4, !4, i64 0}
!4 = !{!"int", !5, i64 0}
!5 = !{!"omnipotent char", !6, i64 0}
!6 = !{!"Simple C/C++ TBAA"}
