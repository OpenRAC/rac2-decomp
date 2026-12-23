#include "names.h"
/* func_L05_0042B2C0 (2128 bytes; Feltzin System and three more levels): the ring-strip builder.
 * A FAKEMATCH unit (owner rulings of 13 and 14 November 2026; config/fakematch.tsv). The C is plain:
 * no volatile, no register pins. What is not the authors' is listed at each site:
 * - the order in which the first scheduling pass issues the instructions is given to the compiler
 *   as a list (#pragma rac2_sched1_order with -frac2-sched1-order): no general rule or source form
 *   found reproduces retail's order, which decides the register allocation and reload's scratch
 *   registers;
 * - two unused locals and one do { } while (0) group.
 * It builds with tools/compiler/transformers/l05_42b2c0_rules.py. The list names insn UIDs, so it
 * holds for this source and these flags only: any change to the function needs a new list. */
#include "common.h"
typedef unsigned int QBC __attribute__((mode(TI)));
typedef union { QBC q; float v[4]; } VBC;
extern VBC g_ring_strip_points[32];
extern float g_ring_strip_positions[][3], g_ring_strip_uvs[][2], g_ring_ring_uvs[][2];
extern unsigned g_ring_strip_colors[], g_ring_ring_colors[];
extern int g_ring_strip_packet_flags __attribute__((sda));
extern void ref_L05_0042B2C0_00(void *, void *, float);
extern void ref_L05_0042B2C0_01(void *, void *, float);
extern void ref_L05_0042B2C0_02(void *, void *, void *);
extern void ref_L05_0042B2C0_03(void *, void *, void *);
extern unsigned long long ref_L05_0042B2C0_04(int);
extern void ref_L05_0042B2C0_05(int, unsigned long long);
extern void ref_L05_0042B2C0_06(void);
extern void ref_L05_0042B2C0_07(int, void *, void *, void *, int);
/* The first scheduling pass's order, one insn UID per place (see the unit comment). */
#pragma rac2_sched1_order 16 45 39 29 10 6 8 14 22 42 32 34 36 12 18 20
#pragma rac2_sched1_order 56 1561 145 58 140 52 1564 62 1567 63 1800 54 60 70 72 66
#pragma rac2_sched1_order 68 1570 1753 74 80 84 86 1573 77 88 90 93 1576 103 101 99
#pragma rac2_sched1_order 105 117 108 110 119 121 123 1585 1588 125 1579 1761 130 1582 131 138
#pragma rac2_sched1_order 128 133 1770 1782 162 164 166 247 168 177 179 181 183 196 198 200
#pragma rac2_sched1_order 1797 202 217 230 219 241 1779 1767 149 260 262 1746 1728 305 1809 1726
#pragma rac2_sched1_order 297 269 1734 286 299 301 1730 282 288 308 1742 1752 1817 272 274 279
#pragma rac2_sched1_order 303 1737 1732 1733 1744 1740 1736 1750 1738 1748 1811 1820 1741 1807 1814 322
#pragma rac2_sched1_order 324 326 369 328 372 342 338 331 340 344 357 353 355 359 362 375
#pragma rac2_sched1_order 364 376 1828 1829 380 396 458 482 502 424 469 476 480 483 500 401
#pragma rac2_sched1_order 426 408 503 415 520 478 445 532 522 430 498 417 523 403 518 410
#pragma rac2_sched1_order 538 449 432 558 631 549 485 505 1684 1686 451 525 540 636 551 460
#pragma rac2_sched1_order 560 464 1621 1622 1802 1672 1674 578 574 576 1646 466 626 1603 562 633
#pragma rac2_sched1_order 1676 583 1648 1688 588 593 599 1698 639 1634 609 604 1600 628 1713 1719
#pragma rac2_sched1_order 1725 669 770 680 772 691 774 712 1694 733 761 756 992 671 986 682
#pragma rac2_sched1_order 693 714 1682 735 1642 758 776 1668 785 787 789 791 802 829 804 1691
#pragma rac2_sched1_order 831 643 833 805 921 834 923 807 924 816 836 859 878 861 898 880
#pragma rac2_sched1_order 900 928 930 941 1679 952 1639 961 1665 972 1722 983 1716 1710 644 1010
#pragma rac2_sched1_order 1129 1017 1056 1019 1106 1021 1064 1132 1145 1034 1047 1023 1066 1114 1049 1095
#pragma rac2_sched1_order 1036 1058 1068 1148 1116 1097 1083 1150 1177 1070 1183 1153 1228 1099 1108 1155
#pragma rac2_sched1_order 1194 1118 1205 1158 1214 1185 1216 1160 1347 1120 1349 1196 1351 1207 1361 1234
#pragma rac2_sched1_order 1335 1328 1230 1232 1290 1301 1338 1330 1218 1245 1256 1267 1278 1353 312 313
#pragma rac2_sched1_order 1371 1428 1373 1431 1377 1379 1381 1605 1383 1387 1390 1607 1385 1392 1394 1397
#pragma rac2_sched1_order 1399 1401 1404 1406 1408 1411 1413 1415 1418 1420 1422 1425 1609 1612 1610 1613
#pragma rac2_sched1_order 1615 1616 1478 1445 1827 1462 1544 1470 1476 1480 1482 1484 1486 1489 1492 1499
#pragma rac2_sched1_order 1496 1501 1435
/* FAKEMATCH: the #pragma rac2_sched1_order list above fixes the pre-reload order of this function's insns */
/* Builds and draws a textured ring-shaped strip around a point, used for the stream effect. */
void gfx_build_textured_ring_strip(VBC *origin, VBC *axis, int texture, unsigned color,
 float advance, float radius, float v_step, float u_step, float start_v, float start_u)
{
    /* FAKEMATCH: q and w are unused; they keep the pseudo register numbers, which break allocation ties */
    float *position, *q, *start_position, *w, *written, *e1, (*ee)[2];
    VBC *ring, *ring_points;
    VBC z_axis, center, delta, radial, rotation, inverse, rotation2, inverse2;
    float tex_u, tex_v, next_u, next_v;
    int k, i, vertex_count, remaining, base, n, row;

    z_axis.q = 0;
    z_axis.v[2] = z_axis.v[3] = 1.0f;
    vertex_count = 0;
    tex_u = start_u;
    qcopy_nc(&center, origin);
    ref_L05_0042B2C0_00(&delta, axis, advance);
    ring = g_ring_strip_points;
    ref_L05_0042B2C0_00(&radial, &z_axis, radius);
    radial.v[3] = 0;
    ref_L05_0042B2C0_01(&rotation, axis, 0.202683404f);
    ref_L05_0042B2C0_00(&inverse, &rotation, -1.0f);
    inverse.v[3] = rotation.v[3];

    ref_L05_0042B2C0_02(&ring[0], &center, &radial);
        g_ring_ring_colors[0] = color;
        g_ring_ring_uvs[0][1] = start_v;
        g_ring_ring_uvs[0][0] = tex_u;
        tex_v = start_v + v_step;
    for (k = 1, i = 29; i >= 0; i--, k++) {
        ref_L05_0042B2C0_03(&radial, &rotation, &radial);
        ref_L05_0042B2C0_03(&radial, &radial, &inverse);
        ref_L05_0042B2C0_02(&ring[k], &center, &radial);
        g_ring_ring_uvs[k][1] = tex_v;
        tex_v += v_step;
        g_ring_ring_colors[k] = color;
        g_ring_ring_uvs[k][0] = start_u;
    }
        { VBC *qs = g_ring_strip_points; VBC *qd = &g_ring_strip_points[31]; qcopy(qd, qs); }
        tex_u += u_step;
        g_ring_ring_uvs[31][1] = tex_v;
        g_ring_ring_uvs[31][0] = start_u;
        g_ring_ring_colors[31] = g_ring_ring_colors[0];
        ref_L05_0042B2C0_02(&center, &center, &delta);
        next_v = start_v + v_step;
    for (row = 1; row < 6; row++) {
        ref_L05_0042B2C0_00(&radial, &z_axis, radius);
        radial.v[3] = 0;
        ref_L05_0042B2C0_01(&rotation2, axis, 0.202683404f);
        ref_L05_0042B2C0_00(&inverse2, &rotation2, -1.0f);
        inverse2.v[3] = rotation2.v[3];
        {
        int first;
        tex_v = start_v;
        first = vertex_count + 1;
        if (row == 5) color &= 0xFFFFFF;
        ee = g_ring_strip_uvs;
        ring_points = g_ring_strip_points;
        start_position = g_ring_strip_positions[vertex_count];
        start_position[0] = g_ring_strip_points[0].v[0];
        start_position[1] = g_ring_strip_points[0].v[1];
        start_position[2] = g_ring_strip_points[0].v[2];
        g_ring_strip_uvs[vertex_count][0] = g_ring_ring_uvs[0][0];
        g_ring_strip_uvs[vertex_count][1] = g_ring_ring_uvs[0][1];
        g_ring_strip_colors[vertex_count] = g_ring_ring_colors[0];
        vertex_count = first;
        g_ring_strip_positions[vertex_count][0] = center.v[0] + radial.v[0];
        g_ring_strip_positions[vertex_count][1] = center.v[1] + radial.v[1];
        g_ring_strip_positions[vertex_count][2] = center.v[2] + radial.v[2];
        g_ring_strip_uvs[vertex_count][1] = tex_v;
        g_ring_strip_uvs[vertex_count][0] = tex_u;
        g_ring_strip_colors[vertex_count] = color;
        { float *written = g_ring_strip_positions[vertex_count]; float x = written[0], y = written[1], z = written[2];
        g_ring_strip_points[0].v[0] = x;
        g_ring_strip_points[0].v[1] = y;
        g_ring_strip_points[0].v[2] = z; }
        g_ring_strip_points[0].v[3] = 0;
        g_ring_ring_uvs[0][0] = tex_u;
        g_ring_ring_colors[0] = color;
        g_ring_ring_uvs[0][1] = g_ring_strip_uvs[vertex_count][1];
        vertex_count++;
        next_u = tex_u + u_step;
        tex_v = next_v;

        for (i = 1; i < 31; i++) {
            e1 = &ee[0][1]; /* FAKEMATCH: loop-invariant set inside the inner loop (ee = E0 base per row): loop moves it and the 00E0 giv's add_val becomes (plus ee 4), so the giv init is retail's (out*8 + 4) + E0 instead of out*8 + (E0+4) */
            position = g_ring_strip_positions[vertex_count];
            position[0] = ring_points[i].v[0];
            position[1] = ring_points[i].v[1];
            position[2] = ring_points[i].v[2];
            g_ring_strip_colors[vertex_count] = g_ring_ring_colors[i];
            e1[vertex_count * 2 - 1] = g_ring_ring_uvs[i][0];
            e1[vertex_count * 2] = g_ring_ring_uvs[i][1];
            vertex_count++;
            ref_L05_0042B2C0_03(&radial, &rotation2, &radial);
            ref_L05_0042B2C0_03(&radial, &radial, &inverse2);
            g_ring_strip_positions[vertex_count][0] = center.v[0] + radial.v[0];
            e1[vertex_count * 2] = tex_v;
            g_ring_strip_positions[vertex_count][1] = center.v[1] + radial.v[1];
            g_ring_ring_uvs[i][1] = e1[vertex_count * 2];
            tex_v += v_step;
            ring_points[i].v[0] = g_ring_strip_positions[vertex_count][0];
            written = g_ring_strip_positions[vertex_count];
            ring_points[i].v[1] = written[1];
            g_ring_strip_positions[vertex_count][2] = ring_points[i].v[2] = center.v[2] + radial.v[2];
            g_ring_strip_colors[vertex_count] = color;
            e1[vertex_count * 2 - 1] = tex_u;
            ring_points[i].v[3] = 0;
            g_ring_ring_colors[i] = color;
            g_ring_ring_uvs[i][0] = tex_u;
            vertex_count++;
        }

        {
        float *end_position, *row_position, *close_position;
        unsigned first_color;
        end_position = g_ring_strip_positions[vertex_count];
        end_position[0] = g_ring_strip_points[i].v[0];
        end_position[1] = g_ring_strip_points[i].v[1];
        end_position[2] = g_ring_strip_points[i].v[2];
        g_ring_strip_uvs[vertex_count][0] = g_ring_ring_uvs[i][0];
        g_ring_strip_uvs[vertex_count][1] = g_ring_ring_uvs[i][1];
        g_ring_strip_colors[vertex_count] = g_ring_ring_colors[i];
        row_position = g_ring_strip_positions[first];
        vertex_count++;
        /* FAKEMATCH: do { } while (0) keeps cse from merging this pointer with the reload pointer below (-frac2-cse2-loop-end-forgets-arith); retail forms the address twice */
        do {
        close_position = g_ring_strip_positions[vertex_count];
        close_position[0] = row_position[0];
        close_position[1] = row_position[1];
        close_position[2] = row_position[2];
        } while (0);
        g_ring_strip_uvs[vertex_count][1] = tex_v;
        g_ring_strip_uvs[vertex_count][0] = tex_u;
        first_color = g_ring_strip_colors[first];
        g_ring_strip_colors[vertex_count] = first_color;
        { float *st = g_ring_strip_positions[vertex_count]; float end_x = st[0], end_y = st[1], end_z = st[2];
        g_ring_strip_points[i].v[0] = end_x;
        g_ring_strip_points[i].v[1] = end_y;
        g_ring_strip_points[i].v[2] = end_z;
        g_ring_strip_points[i].v[3] = 0; }
        g_ring_ring_uvs[i][0] = tex_u;
        g_ring_ring_colors[i] = first_color;
        g_ring_ring_uvs[i][1] = g_ring_strip_uvs[vertex_count][1];
        }
        vertex_count++;
        tex_u = next_u;
        ref_L05_0042B2C0_02(&center, &center, &delta);
        }
    }

    ref_L05_0042B2C0_05(6, ref_L05_0042B2C0_04(texture));
    ref_L05_0042B2C0_05(0x42, 0x8000000040ULL | ((long long)g_ring_strip_packet_flags << 2));
    ref_L05_0042B2C0_05(8, 0);
    ref_L05_0042B2C0_05(0x14, 0xFF9000000260ULL);
    ref_L05_0042B2C0_05(0x47, 0x53001);
    ref_L05_0042B2C0_05(0x4A, 0);
    ref_L05_0042B2C0_06();
        remaining = 320;
        base = 0;
    while (1) {
        n = remaining < 149 ? remaining : 148;
        ref_L05_0042B2C0_07(n, g_ring_strip_positions[base], &g_ring_strip_colors[base], g_ring_strip_uvs[base], 1);
        remaining -= n;
        if (remaining > 0) {
            remaining += 2;
            base += n - 2;
        } else
            break;
    }
}
