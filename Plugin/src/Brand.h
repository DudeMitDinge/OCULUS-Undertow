#pragma once
// OCULUS Display paths from the suite wordmark.
namespace maw {
juce::Path lettering()
        {
            juce::Path p;
            p.setUsingNonZeroWinding (false);
            p.startNewSubPath (47, 0);
            p.cubicTo (17, 0, 0, 22, 0, 55);
            p.cubicTo (0, 79, 10, 98, 29, 106);
            p.lineTo (65, 106);
            p.cubicTo (85, 97, 94, 78, 94, 55);
            p.cubicTo (94, 22, 77, 0, 47, 0);
            p.closeSubPath();
            p.addEllipse (23, 19, 48, 71);
            p.startNewSubPath (176, 14);
            p.cubicTo (168, 5, 157, 0, 144, 0);
            p.cubicTo (114, 0, 95, 23, 95, 55);
            p.cubicTo (95, 79, 105, 97, 124, 106);
            p.lineTo (161, 106);
            p.quadraticTo (170, 102, 178, 94);
            p.lineTo (164, 79);
            p.quadraticTo (156, 89, 145, 89);
            p.cubicTo (127, 89, 119, 74, 119, 54);
            p.cubicTo (119, 34, 129, 19, 145, 19);
            p.quadraticTo (155, 19, 163, 28);
            p.closeSubPath();
            const auto u = [&p] (float x)
            {
                p.startNewSubPath (x, 2);
                p.lineTo (x, 63);
                p.quadraticTo (x, 96, x + 24, 106);
                p.lineTo (x + 59, 106);
                p.quadraticTo (x + 82, 96, x + 82, 63);
                p.lineTo (x + 82, 2);
                p.lineTo (x + 60, 2);
                p.lineTo (x + 60, 63);
                p.quadraticTo (x + 60, 89, x + 41, 89);
                p.quadraticTo (x + 22, 89, x + 22, 63);
                p.lineTo (x + 22, 2);
                p.closeSubPath();
            };
            u (179);
            p.startNewSubPath (266, 2);
            p.lineTo (288, 2);
            p.lineTo (288, 88);
            p.lineTo (335, 88);
            p.lineTo (335, 106);
            p.lineTo (266, 106);
            p.closeSubPath();
            u (336);
            p.startNewSubPath (493, 14);
            p.cubicTo (477, -4, 444, -6, 429, 11);
            p.cubicTo (412, 30, 423, 51, 443, 59);
            p.lineTo (463, 68);
            p.cubicTo (485, 78, 464, 103, 432, 77);
            p.lineTo (419, 93);
            p.quadraticTo (425, 101, 439, 106);
            p.lineTo (477, 106);
            p.cubicTo (502, 94, 505, 62, 475, 49);
            p.lineTo (455, 40);
            p.cubicTo (431, 30, 451, 6, 480, 28);
            p.closeSubPath();
            return p;
        }

        }
