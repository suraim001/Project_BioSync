void drawSystemPage()
{
    display.clearDisplay();

    drawStatusIcons();

    display.setCursor(0,0);

    display.println("SYSTEM");

    display.println("-----------");

    display.print("UP:");

    display.println(
        millis()/1000);

    display.print("FREE:");

    display.println(
        ESP.getFreeHeap());

    display.print("PAGE:");

    display.println(currentPage);

    display.display();
}