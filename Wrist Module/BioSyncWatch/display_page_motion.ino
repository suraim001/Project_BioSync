void drawMotionPage()
{
    display.clearDisplay();

    drawStatusIcons();

    display.setCursor(0,0);

    display.println("MOTION");

    display.println("-----------");

    display.print("AX:");
    display.println(motion.ax,1);

    display.print("AY:");
    display.println(motion.ay,1);

    display.print("AZ:");
    display.println(motion.az,1);

    display.print("G:");
    display.println(motion.totalAccel,2);

    display.display();
}