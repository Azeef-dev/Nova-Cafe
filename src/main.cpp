#include "raylib.h"
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <ctime>
#include <windows.h>   // <-- Windows Print System ke liye zaroori hai

// Helper: Price format ($0.00)
std::string FormatPrice(float price) {
    std::stringstream ss;
    ss << "$" << std::fixed << std::setprecision(2) << price;
    return ss.str();
}

// Current Date & Time generator
std::string GetCurrentDateTime() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%d/%m/%Y  %I:%M %p", ltm);
    return std::string(buffer);
}

// Structures
struct Product {
    int id;
    std::string name;
    std::string category;
    float price;
    Color accent;
};

struct CartItem {
    Product product;
    int quantity;
};

// 1. Text Receipt File Save Function
void GenerateReceiptFile(int orderNum, const std::string& timeStr, const std::vector<CartItem>& items, float subtotal, float tax, float total) {
    std::ofstream file("latest_receipt.txt");
    if (file.is_open()) {
        file << "========================================\n";
        file << "               NovaPOS                  \n";
        file << "       PREMIUM CAFE & RETAIL           \n";
        file << "========================================\n";
        file << "Order ID: #NV-" << orderNum << "\n";
        file << "Date/Time: " << timeStr << "\n";
        file << "Cashier : Azeef Ashraf\n";
        file << "----------------------------------------\n";
        file << std::left << std::setw(20) << "Item" << std::setw(8) << "Qty" << "Price\n";
        file << "----------------------------------------\n";
        for (const auto& item : items) {
            file << std::left << std::setw(20) << item.product.name.substr(0, 18) 
                 << std::setw(8) << item.quantity 
                 << FormatPrice(item.product.price * item.quantity) << "\n";
        }
        file << "----------------------------------------\n";
        file << "Subtotal:        " << FormatPrice(subtotal) << "\n";
        file << "GST Tax (5%):    " << FormatPrice(tax) << "\n";
        file << "GRAND TOTAL:     " << FormatPrice(total) << "\n";
        file << "========================================\n";
        file << "         THANK YOU FOR YOUR VISIT!      \n";
        file << "========================================\n";
        file.close();
    }
}

// 2. REAL HARD COPY PRINT FUNCTION (Direct to Physical Printer)
void PrintHardCopy() {
    // Windows API command jo default printer par file print karti hai
    ShellExecuteA(NULL, "print", "latest_receipt.txt", NULL, NULL, SW_HIDE);
}

int main() {
    const int screenWidth = 1200;
    const int screenHeight = 720;
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(screenWidth, screenHeight, "NovaPOS - Enterprise Retail Suite");

    // Load Poppins Font
    Font font = LoadFontEx("assets/Poppins-Regular.ttf", 36, 0, 250);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);

    // Modern Color Palette
    Color bgDark      = { 15, 23, 42, 255 };
    Color panelBg     = { 30, 41, 59, 255 };
    Color cardBg      = { 51, 65, 85, 255 };
    Color textLight   = { 248, 250, 252, 255 };
    Color textDim     = { 148, 163, 184, 255 };
    Color primary     = { 99, 102, 241, 255 };
    Color success     = { 16, 185, 129, 255 };
    Color orangeBtn   = { 249, 115, 22, 255 };
    
    // Receipt Paper Palette
    Color receiptBg   = { 252, 252, 252, 255 };
    Color receiptInk  = { 30, 30, 30, 255 };
    Color receiptMute = { 110, 110, 110, 255 };

    // Inventory Catalog
    std::vector<Product> catalog = {
        {1, "Espresso Roast", "Drinks", 3.50f, {245, 158, 11, 255}},
        {2, "Caramel Latte", "Drinks", 4.75f, {217, 119, 6, 255}},
        {3, "Matcha Ice Tea", "Drinks", 4.20f, {16, 185, 129, 255}},
        {4, "Cheeseburger", "Food", 8.50f, {239, 68, 68, 255}},
        {5, "Truffle Fries", "Food", 4.50f, {234, 179, 8, 255}},
        {6, "Club Sandwich", "Food", 6.80f, {249, 115, 22, 255}},
        {7, "Croissant", "Bakery", 3.20f, {168, 85, 247, 255}},
        {8, "Blueberry Muffin", "Bakery", 2.90f, {139, 92, 246, 255}},
        {9, "Choco Donut", "Bakery", 2.50f, {236, 72, 153, 255}}
    };

    std::vector<std::string> categories = { "All", "Drinks", "Food", "Bakery" };
    int selectedCategory = 0;

    std::vector<CartItem> cart;
    std::vector<CartItem> lastReceiptItems;
    
    float totalSalesRevenue = 0.0f;
    int orderCounter = 1001;
    bool showReceiptModal = false;
    std::string printStatus = "";
    
    float rSubtotal = 0.0f, rTax = 0.0f, rTotal = 0.0f;
    std::string orderTimestamp = "";

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        Vector2 mousePos = GetMousePosition();

        // ---------------- INTERACTION ----------------
        if (!showReceiptModal) {
            // Category Select
            for (size_t i = 0; i < categories.size(); i++) {
                Rectangle catBtn = { (float)(50 + i * 110), 90, 100, 36 };
                if (CheckCollisionPointRec(mousePos, catBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    selectedCategory = i;
                }
            }

            // Add Product to Cart
            int displayIdx = 0;
            for (auto& item : catalog) {
                if (selectedCategory != 0 && categories[selectedCategory] != item.category) continue;

                int col = displayIdx % 3;
                int row = displayIdx / 3;
                Rectangle cardRect = { (float)(50 + col * 225), (float)(145 + row * 160), 210, 145 };

                if (CheckCollisionPointRec(mousePos, cardRect) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    bool found = false;
                    for (auto& c : cart) {
                        if (c.product.id == item.id) {
                            c.quantity++;
                            found = true;
                            break;
                        }
                    }
                    if (!found) cart.push_back({ item, 1 });
                }
                displayIdx++;
            }

            // Cart Quantity Buttons
            for (size_t i = 0; i < cart.size(); i++) {
                float y = 145 + i * 55;
                Rectangle minusBtn = { 1040, y + 5, 26, 26 };
                Rectangle plusBtn  = { 1100, y + 5, 26, 26 };

                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    if (CheckCollisionPointRec(mousePos, minusBtn)) {
                        cart[i].quantity--;
                        if (cart[i].quantity <= 0) {
                            cart.erase(cart.begin() + i);
                            break;
                        }
                    } else if (CheckCollisionPointRec(mousePos, plusBtn)) {
                        cart[i].quantity++;
                    }
                }
            }

            // Checkout Calculation
            float currentSub = 0.0f;
            for (auto& c : cart) currentSub += c.product.price * c.quantity;
            float currentTax = currentSub * 0.05f;
            float currentTot = currentSub + currentTax;

            // PAY & PRINT INVOICE CLICK
            Rectangle checkoutBtn = { 760, 625, 360, 42 };
            if (!cart.empty() && CheckCollisionPointRec(mousePos, checkoutBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                rSubtotal = currentSub;
                rTax = currentTax;
                rTotal = currentTot;
                lastReceiptItems = cart;
                orderTimestamp = GetCurrentDateTime();

                // Save receipt on Hard Drive
                GenerateReceiptFile(orderCounter, orderTimestamp, lastReceiptItems, rSubtotal, rTax, rTotal);

                totalSalesRevenue += rTotal;
                cart.clear();
                printStatus = "";
                showReceiptModal = true;
            }
        } else {
            // Receipt Modal Buttons
            Rectangle printHardCopyBtn = { 435, 645, 170, 42 };
            Rectangle closeBtn         = { 615, 645, 150, 42 };

            // Send to Physical Printer button click
            if (CheckCollisionPointRec(mousePos, printHardCopyBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                PrintHardCopy();
                printStatus = "Sent to printer!";
            }

            // Close / Next Order
            if (CheckCollisionPointRec(mousePos, closeBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                orderCounter++;
                showReceiptModal = false;
            }
        }

        // ---------------- RENDERING ----------------
        BeginDrawing();
        ClearBackground(bgDark);

        // TOP APP BAR
        DrawRectangle(0, 0, screenWidth, 70, panelBg);
        DrawTextEx(font, "NovaPOS.", (Vector2){ 50, 18 }, 28, 1, primary);
        DrawTextEx(font, "Counter #01 | Cashier: Azeef", (Vector2){ 190, 25 }, 16, 1, textDim);

        std::string stats = "Total Sales: " + FormatPrice(totalSalesRevenue) + " | Orders: " + std::to_string(orderCounter - 1001);
        DrawTextEx(font, stats.c_str(), (Vector2){ 780, 25 }, 16, 1, success);

        // CATEGORIES
        for (size_t i = 0; i < categories.size(); i++) {
            Rectangle catBtn = { (float)(50 + i * 110), 90, 100, 36 };
            bool isSelected = (selectedCategory == (int)i);
            DrawRectangleRounded(catBtn, 0.4f, 6, isSelected ? primary : panelBg);
            DrawTextEx(font, categories[i].c_str(), (Vector2){ catBtn.x + 22, catBtn.y + 8 }, 16, 1, textLight);
        }

        // PRODUCT CATALOG
        int displayIdx = 0;
        for (auto& item : catalog) {
            if (selectedCategory != 0 && categories[selectedCategory] != item.category) continue;

            int col = displayIdx % 3;
            int row = displayIdx / 3;
            Rectangle card = { (float)(50 + col * 225), (float)(145 + row * 160), 210, 145 };
            bool isHover = CheckCollisionPointRec(mousePos, card);

            DrawRectangleRounded(card, 0.12f, 6, isHover ? cardBg : panelBg);

            Rectangle tag = { card.x + 15, card.y + 15, 60, 20 };
            DrawRectangleRounded(tag, 0.5f, 4, item.accent);
            DrawTextEx(font, item.category.c_str(), (Vector2){ tag.x + 8, tag.y + 3 }, 12, 1, bgDark);

            DrawTextEx(font, item.name.c_str(), (Vector2){ card.x + 15, card.y + 50 }, 16, 1, textLight);
            DrawTextEx(font, FormatPrice(item.price).c_str(), (Vector2){ card.x + 15, card.y + 100 }, 22, 1, success);

            displayIdx++;
        }

        // CART PANEL
        Rectangle cartPanel = { 730, 90, 420, 580 };
        DrawRectangleRounded(cartPanel, 0.08f, 8, panelBg);
        DrawTextEx(font, "Current Order", (Vector2){ 760, 110 }, 22, 1, textLight);

        float currentSub = 0.0f;
        for (size_t i = 0; i < cart.size(); i++) {
            float y = 145 + i * 55;
            currentSub += cart[i].product.price * cart[i].quantity;

            DrawTextEx(font, cart[i].product.name.c_str(), (Vector2){ 760, y }, 16, 1, textLight);
            DrawTextEx(font, FormatPrice(cart[i].product.price * cart[i].quantity).c_str(), (Vector2){ 760, y + 20 }, 14, 1, textDim);

            // [-] button
            Rectangle minusBtn = { 1040, y + 5, 26, 26 };
            DrawRectangleRounded(minusBtn, 0.3f, 4, cardBg);
            DrawTextEx(font, "-", (Vector2){ minusBtn.x + 9, minusBtn.y + 4 }, 16, 1, textLight);

            // Qty
            DrawTextEx(font, std::to_string(cart[i].quantity).c_str(), (Vector2){ 1076, y + 8 }, 16, 1, primary);

            // [+] button
            Rectangle plusBtn = { 1100, y + 5, 26, 26 };
            DrawRectangleRounded(plusBtn, 0.3f, 4, cardBg);
            DrawTextEx(font, "+", (Vector2){ plusBtn.x + 7, plusBtn.y + 5 }, 16, 1, textLight);

            DrawLine(760, y + 48, 1120, y + 48, (Color){ 51, 65, 85, 150 });
        }

        if (cart.empty()) {
            DrawTextEx(font, "Cart empty. Click cards to add.", (Vector2){ 760, 240 }, 16, 1, textDim);
        }

        // Summary
        float currentTax = currentSub * 0.05f;
        float currentTot = currentSub + currentTax;

        DrawLine(760, 520, 1120, 520, (Color){ 100, 116, 139, 255 });
        DrawTextEx(font, "Subtotal", (Vector2){ 760, 535 }, 14, 1, textDim);
        DrawTextEx(font, FormatPrice(currentSub).c_str(), (Vector2){ 1060, 535 }, 14, 1, textLight);

        DrawTextEx(font, "Tax (5%)", (Vector2){ 760, 560 }, 14, 1, textDim);
        DrawTextEx(font, FormatPrice(currentTax).c_str(), (Vector2){ 1060, 560 }, 14, 1, textLight);

        DrawTextEx(font, "Grand Total", (Vector2){ 760, 585 }, 20, 1, textLight);
        DrawTextEx(font, FormatPrice(currentTot).c_str(), (Vector2){ 1040, 585 }, 22, 1, success);

        // PAY & PRINT INVOICE BUTTON
        Rectangle checkoutBtn = { 760, 625, 360, 42 };
        bool isHoverCheckout = CheckCollisionPointRec(mousePos, checkoutBtn);
        Color btnCol = cart.empty() ? cardBg : (isHoverCheckout ? success : primary);
        DrawRectangleRounded(checkoutBtn, 0.25f, 6, btnCol);
        DrawTextEx(font, "PAY & VIEW INVOICE", (Vector2){ checkoutBtn.x + 95, checkoutBtn.y + 12 }, 15, 1, textLight);

        // =========================================================
        // REALISTIC THERMAL RECEIPT MODAL (SCREEN PAR INVOICE)
        // =========================================================
        if (showReceiptModal) {
            DrawRectangle(0, 0, screenWidth, screenHeight, (Color){ 0, 0, 0, 200 });

            Rectangle paper = { 420, 25, 360, 600 };
            DrawRectangleRounded(paper, 0.03f, 4, receiptBg);

            // Receipt Header
            DrawTextEx(font, "NovaPOS CAFE", (Vector2){ 515, 45 }, 22, 1, receiptInk);
            DrawTextEx(font, "102 Boulevard, Main Market", (Vector2){ 505, 75 }, 12, 1, receiptMute);
            DrawTextEx(font, "Tel: +92 300 1234567", (Vector2){ 530, 92 }, 12, 1, receiptMute);

            // Metadata
            std::string ordStr = "Receipt #: NV-" + std::to_string(orderCounter);
            DrawTextEx(font, ordStr.c_str(), (Vector2){ 440, 120 }, 13, 1, receiptInk);
            DrawTextEx(font, orderTimestamp.c_str(), (Vector2){ 440, 138 }, 12, 1, receiptMute);
            DrawTextEx(font, "Cashier: Azeef Ashraf", (Vector2){ 440, 154 }, 12, 1, receiptMute);

            // Dashed Divider
            DrawTextEx(font, "--------------------------------------------", (Vector2){ 440, 170 }, 14, 1, receiptMute);
            DrawTextEx(font, "ITEM               QTY      TOTAL", (Vector2){ 440, 185 }, 12, 1, receiptInk);
            DrawTextEx(font, "--------------------------------------------", (Vector2){ 440, 198 }, 14, 1, receiptMute);

            // Item List
            for (size_t i = 0; i < lastReceiptItems.size(); i++) {
                float y = 215 + i * 22;
                if (y > 410) break;

                std::string iName = lastReceiptItems[i].product.name;
                if (iName.length() > 14) iName = iName.substr(0, 12) + "..";

                DrawTextEx(font, iName.c_str(), (Vector2){ 440, y }, 13, 1, receiptInk);
                DrawTextEx(font, std::to_string(lastReceiptItems[i].quantity).c_str(), (Vector2){ 570, y }, 13, 1, receiptInk);
                DrawTextEx(font, FormatPrice(lastReceiptItems[i].product.price * lastReceiptItems[i].quantity).c_str(), (Vector2){ 680, y }, 13, 1, receiptInk);
            }

            // Calculation Details
            DrawTextEx(font, "--------------------------------------------", (Vector2){ 440, 420 }, 14, 1, receiptMute);
            DrawTextEx(font, "Subtotal:", (Vector2){ 440, 438 }, 13, 1, receiptMute);
            DrawTextEx(font, FormatPrice(rSubtotal).c_str(), (Vector2){ 680, 438 }, 13, 1, receiptInk);

            DrawTextEx(font, "Tax (5% GST):", (Vector2){ 440, 458 }, 13, 1, receiptMute);
            DrawTextEx(font, FormatPrice(rTax).c_str(), (Vector2){ 680, 458 }, 13, 1, receiptInk);

            DrawTextEx(font, "TOTAL PAID:", (Vector2){ 440, 485 }, 18, 1, receiptInk);
            DrawTextEx(font, FormatPrice(rTotal).c_str(), (Vector2){ 660, 485 }, 20, 1, success);

            DrawTextEx(font, "--------------------------------------------", (Vector2){ 440, 510 }, 14, 1, receiptMute);

            // Simulated Barcode
            for (int b = 0; b < 45; b++) {
                int barWidth = (b % 3 == 0) ? 3 : ((b % 2 == 0) ? 1 : 2);
                DrawRectangle(470 + (b * 6), 530, barWidth, 30, receiptInk);
            }
            DrawTextEx(font, "* NV - 2 0 2 4 - S A L E *", (Vector2){ 505, 565 }, 11, 1, receiptMute);

            if (!printStatus.empty()) {
                DrawTextEx(font, printStatus.c_str(), (Vector2){ 530, 582 }, 12, 1, success);
            }

            // MODAL BUTTONS (Hard Copy Print & Close)
            Rectangle printHardCopyBtn = { 430, 645, 180, 42 };
            Rectangle closeBtn         = { 625, 645, 145, 42 };

            // Print to Physical Printer Button (Orange)
            DrawRectangleRounded(printHardCopyBtn, 0.25f, 6, orangeBtn);
            DrawTextEx(font, "PRINT HARD COPY", (Vector2){ printHardCopyBtn.x + 18, printHardCopyBtn.y + 12 }, 14, 1, textLight);

            // Next Order Button (Green)
            DrawRectangleRounded(closeBtn, 0.25f, 6, success);
            DrawTextEx(font, "Next Order", (Vector2){ closeBtn.x + 35, closeBtn.y + 12 }, 14, 1, textLight);
        }

        EndDrawing();
    }

    UnloadFont(font);
    CloseWindow();
    return 0;
}