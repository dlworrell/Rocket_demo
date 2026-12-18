// SPDX-FileCopyrightText: 2014, 2026 Donovan Worrell
// SPDX-License-Identifier: LicenseRef-RocketDemo-NonCommercial-1.0

package rocketdemo;

/** Draws a rocket ship in ASCII. Author: Donovan Worrell. */


public class RocketDemo {

    private static int HEIGHT = 5;


    public static void main(String[] args) {

        nCone();
        body1();
        body2();
        engine();

    }

    //  Creates the nose cone and engine pattern of the rocket.
    private static void renderNN() {

        for (int whiteSpace = 1; whiteSpace <= HEIGHT - 1; whiteSpace++) {
            for (int minus = 1; minus <= HEIGHT - whiteSpace; minus++) {
                System.out.print(" ");
            }
            for (int forslash = 1; forslash <= whiteSpace; forslash++) {
                System.out.print("/");
            }
            System.out.print("**");
            for (int backSlash = 1; backSlash <= whiteSpace; backSlash++) {
                System.out.print("\\");
            }
            System.out.println();
        }

    }

    //  Creates the body with the triangle shapes vertical.
    private static void renderVertical() {

        for (int core = 1; core <= HEIGHT / 2; core++) {
            System.out.print("|");
            for (int periodOne = 1; periodOne <= HEIGHT / 2 - core; periodOne++) {
                System.out.print(".");
            }
            for (int slashgroupOne = 1; slashgroupOne <= core; slashgroupOne++) {
                System.out.print("/\\");
            }
            for (int periodTwo = 1; periodTwo <= HEIGHT / 2 - core; periodTwo++) {
                System.out.print(".");
            }
            for (int periodThree = 1; periodThree <= HEIGHT / 2 - core; periodThree++) {
                System.out.print(".");
            }
            for (int slashgroupTwo = 1; slashgroupTwo <= core; slashgroupTwo++) {
                System.out.print("/\\");
            }
            for (int periodFour = 1; periodFour <= HEIGHT / 2 - core; periodFour++) {
                System.out.print(".");
            }
            System.out.println("|");
        }

    }

    //  Creates the body with the triangle shapes inverted.
    private static void renderInverted() {

        for (int core = 1; core <= HEIGHT / 2; core++) {
            System.out.print("|");
            for (int periodOne = 1; periodOne <= core - 1; periodOne++) {
                System.out.print(".");
            }
            for (int slashgroupOne = HEIGHT / 2; slashgroupOne >= core; slashgroupOne--) {
                System.out.print("\\/");
            }
            for (int periodTwo = 1; periodTwo <= core - 1; periodTwo++) {
                System.out.print(".");
            }
            for (int periodThree = 1; periodThree <= core - 1; periodThree++) {
                System.out.print(".");
            }
            for (int slashgroupTwo = HEIGHT / 2; slashgroupTwo >= core; slashgroupTwo--) {
                System.out.print("\\/");
            }
            for (int periodFour = 1; periodFour <= core - 1; periodFour++) {
                System.out.print(".");
            }
            System.out.println("|");
        }
    }

    //  Creates the line that appears between the nose cone, bodies and engine.
    private static void renderLine() {

        System.out.print("+");
        for (int line = 1; line <= HEIGHT; line++) {
            System.out.print("=*");
        }
        System.out.print("+");
        System.out.println();
    }

    private static void setHeight() {

        if (HEIGHT % 2 == 1) {
            HEIGHT = HEIGHT + 1;
            //}else if(HEIGHT%2 == 0){
            // HEIGHT = HEIGHT - 1;
        }
    }

    //  The following lines draw out the rocket by using the previous methods under the correct class names.
    private static void nCone() {

        setHeight();
        renderNN();
        renderLine();
    }

    private static void body1() {

        setHeight();
        renderVertical();
        renderInverted();
        renderLine();
    }

    private static void body2() {

        setHeight();
        renderInverted();
        renderVertical();
        renderLine();
    }

    private static void engine() {

        setHeight();
        renderNN();
    }

}
