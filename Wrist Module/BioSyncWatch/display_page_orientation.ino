void drawOrientationPage()
{
    display.clearDisplay();
    
    drawStatusIcons();

    display.setCursor(0,0);

    display.println("GYROSCOPE");

    display.println("-----------");

    display.print("GX:");
    display.println(motion.gx,1);

    display.print("GY:");
    display.println(motion.gy,1);

    display.print("GZ:");
    display.println(motion.gz,1);

    display.display();
}