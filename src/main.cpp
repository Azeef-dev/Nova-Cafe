#include "raylib.h"
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>

// Helper: Float ko clean currency format ($0.00) me badalna
std::string FormatPrice(float price) {
    std::stringstream ss;
    ss << "$" << std::fixed << std::setprecision(2) << price;
    return ss.str();
}

// Product Structure
struct Product {
    int id;
    std::string name;
    std::string category;
    float price;
    Color accent;
};

// Cart Item Structure
struct CartItem {
    Product product;
    int quantity;
};

int main() {
    // 1. Desktop Window Settings (HD Modern Resolution)
    const int screenWidth = 1200;
    const int screenHeight = 720;
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(screenWidth, screenHeight, "NovaPOS - Enterprise Retail Suite");

    // 2. Load Poppins Font
    Font font = LoadFontEx("assets/Poppins-Regular.ttf", 36, 0, 250);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);

    // 3. Modern Color Palette
    Color bgDark      = { 15, 23, 42, 255 };     // Deep Midnight Slate
    Color panelBg     = { 30, 41, 59, 255 };     // Navy Card
    Color cardBg      = { 51, 65, 85, 255 };     // Product Card
    Color textLight   = { 248, 250, 252, 255 };  // Main text
    Color textDim     = { 148, 163, 184, 255 };  // Secondary text
    Color primary     = { 99, 102, 241, 255 };   // Indigo Accent
    Color success     = { 16, 185, 129, 255 };   // Emerald Green
    Color danger      = { 239, 68, 68, 255 };    // Coral Red

    // 4. Inventory Data
    std::vector<Product> catalog = {
        {1, "Espresso Roast", "Drinks", 3.50f, {245, 158, 11, 255}},
        {2, "Caramel Latte", "Drinks", 4.75f, {217, 119, 6, 255}},
        {3, "Matcha Ice Tea", "Drinks", 4.20f, {16, 185, 129, 255}},
        {4, "Double Cheeseburger", "Food", 8.50f, {239, 68, 68, 255}},
        {5, "Crispy Truffle Fries", "Food", 4.50f, {234, 179, 8, 255}},
        {6, "Club Sandwich", "Food", 6.80f, {249, 115, 22, 255}},
        {7, "Artisan Croissant", "Bakery", 3.20f, {168, 85, 247, 255}},
        {8, "Blueberry Muffin", "Bakery", 2.90f, {139, 92, 246, 255}},
        {9, "Choco Donut", "Bakery", 2.50f, {236, 72, 153, 255}}
    };

    std::vector<std::string> categories = { "All", "Drinks", "Food", "Bakery" };
    int selectedCategory = 0;

    std::vector<CartItem> cart;
    float totalSalesRevenue = 0.0f;
    int totalOrdersCount = 0;
    bool showCheckoutModal = false;
    float lastOrderTotal = 0.0f;

    SetTargetFPS(60);

    // --- Main App Loop ---
    while (!WindowShouldClose()) {
        Vector2 mousePos = GetMousePosition();

        // ------------------ LOGIC & EVENTS ------------------
        if (!showCheckoutModal) {
            // Category Buttons Click Check
            for (size_t i = 0; i < categories.size(); i++) {
                Rectangle catBtn = { (float)(50 + i * 110), 90, 100, 36 };
                if (CheckCollisionPointRec(mousePos, catBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    selectedCategory = i;
                }
            }

            // Product Cards Click (Add to Cart)
            int displayIndex = 0;
            for (auto& item : catalog) {
                if (selectedCategory != 0 && categories[selectedCategory] != item.category) continue;

                int col = displayIndex % 3;
                int row = displayIndex / 3;
                Rectangle cardRect = { (float)(50 + col * 225), (float)(145 + row * 160), 210, 145 };

                if (CheckCollisionPointRec(mousePos, cardRect) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    bool found = false;
                    for (auto& cItem : cart) {
                        if (cItem.product.id == item.id) {
                            cItem.quantity++;
                            found = true;
                            break;
                        }
                    }
                    if (!found) cart.push_back({ item, 1 });
                }
                displayIndex++;
            }

            // Cart Items Quantity Controls (+, -, Remove)
            for (size_t i = 0; i < cart.size(); i++) {
                float y = 140 + i * 60;
                Rectangle minusBtn = { 1040, y + 10, 26, 26 };
                Rectangle plusBtn  = { 1100, y + 10, 26, 26 };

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

            // Calculate Totals
            float subtotal = 0.0f;
            for (auto& ci : cart) subtotal += ci.product.price * ci.quantity;
            float tax = subtotal * 0.05f; // 5% Tax
            float grandTotal = subtotal + tax;

            // Checkout Button Click
            Rectangle checkoutBtn = { 760, 620, 390, 50 };
            if (!cart.empty() && CheckCollisionPointRec(mousePos, checkoutBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                lastOrderTotal = grandTotal;
                totalSalesRevenue += grandTotal;
                totalOrdersCount++;
                cart.clear();
                showCheckoutModal = true;
            }
        } else {
            // Modal Dismiss
            Rectangle modalCloseBtn = { 510, 420, 180, 45 };
            if (CheckCollisionPointRec(mousePos, modalCloseBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                showCheckoutModal = false;
            }
        }

        // ------------------ RENDERING UI ------------------
        BeginDrawing();
        ClearBackground(bgDark);

        // TOP NAV BAR
        DrawRectangle(0, 0, screenWidth, 70, panelBg);
        DrawTextEx(font, "NovaPOS.", (Vector2){ 50, 18 }, 28, 1, primary);
        DrawTextEx(font, "Terminal #01 | Cashier: Azeef", (Vector2){ 190, 25 }, 16, 1, textDim);

        // Revenue & Order Mini-Stats
        std::string stats = "Orders: " + std::to_string(totalOrdersCount) + "  |  Total Sales: " + FormatPrice(totalSalesRevenue);
        DrawTextEx(font, stats.c_str(), (Vector2){ 780, 25 }, 16, 1, success);

        // CATEGORY PILLS
        for (size_t i = 0; i < categories.size(); i++) {
            Rectangle catBtn = { (float)(50 + i * 110), 90, 100, 36 };
            bool isSelected = (selectedCategory == (int)i);
            DrawRectangleRounded(catBtn, 0.4f, 6, isSelected ? primary : panelBg);
            DrawTextEx(font, categories[i].c_str(), (Vector2){ catBtn.x + 22, catBtn.y + 8 }, 16, 1, textLight);
        }

        // PRODUCT CATALOG GRID (Left Area)
        int displayIdx = 0;
        for (auto& item : catalog) {
            if (selectedCategory != 0 && categories[selectedCategory] != item.category) continue;

            int col = displayIdx % 3;
            int row = displayIdx / 3;
            Rectangle card = { (float)(50 + col * 225), (float)(145 + row * 160), 210, 145 };
            bool isHover = CheckCollisionPointRec(mousePos, card);

            // Card body
            DrawRectangleRounded(card, 0.12f, 6, isHover ? cardBg : panelBg);

            // Colored tag pill
            Rectangle tag = { card.x + 15, card.y + 15, 60, 20 };
            DrawRectangleRounded(tag, 0.5f, 4, item.accent);
            DrawTextEx(font, item.category.c_str(), (Vector2){ tag.x + 8, tag.y + 3 }, 12, 1, bgDark);

            // Name & Price
            DrawTextEx(font, item.name.c_str(), (Vector2){ card.x + 15, card.y + 50 }, 16, 1, textLight);
            DrawTextEx(font, FormatPrice(item.price).c_str(), (Vector2){ card.x + 15, card.y + 100 }, 22, 1, success);

            displayIdx++;
        }

        // RIGHT PANEL: CURRENT ORDER / CART
        Rectangle cartPanel = { 730, 90, 420, 580 };
        DrawRectangleRounded(cartPanel, 0.08f, 8, panelBg);
        DrawTextEx(font, "Current Order", (Vector2){ 760, 110 }, 22, 1, textLight);

        // Cart Items List
        float currentSubtotal = 0.0f;
        for (size_t i = 0; i < cart.size(); i++) {
            float y = 150 + i * 55;
            currentSubtotal += cart[i].product.price * cart[i].quantity;

            DrawTextEx(font, cart[i].product.name.c_str(), (Vector2){ 760, y }, 16, 1, textLight);
            DrawTextEx(font, FormatPrice(cart[i].product.price * cart[i].quantity).c_str(), (Vector2){ 760, y + 20 }, 14, 1, textDim);

            // [-] button
            Rectangle minusBtn = { 1040, y + 5, 26, 26 };
            DrawRectangleRounded(minusBtn, 0.3f, 4, cardBg);
            DrawTextEx(font, "-", (Vector2){ minusBtn.x + 9, minusBtn.y + 4 }, 16, 1, textLight);

            // Quantity
            std::string qStr = std::to_string(cart[i].quantity);
            DrawTextEx(font, qStr.c_str(), (Vector2){ 1076, y + 8 }, 16, 1, primary);

            // [+] button
            Rectangle plusBtn = { 1100, y + 5, 26, 26 };
            DrawRectangleRounded(plusBtn, 0.3f, 4, cardBg);
            DrawTextEx(font, "+", (Vector2){ plusBtn.x + 7, plusBtn.y + 5 }, 16, 1, textLight);

            DrawLine(760, y + 48, 1120, y + 48, (Color){ 51, 65, 85, 150 });
        }

        if (cart.empty()) {
            DrawTextEx(font, "Cart is empty. Click items to add.", (Vector2){ 760, 240 }, 16, 1, textDim);
        }

        // Bill Summary at Bottom
        float tax = currentSubtotal * 0.05f;
        float finalTotal = currentSubtotal + tax;

        DrawLine(760, 520, 1120, 520, (Color){ 100, 116, 139, 255 });
        DrawTextEx(font, "Subtotal", (Vector2){ 760, 535 }, 14, 1, textDim);
        DrawTextEx(font, FormatPrice(currentSubtotal).c_str(), (Vector2){ 1060, 535 }, 14, 1, textLight);

        DrawTextEx(font, "Tax (5%)", (Vector2){ 760, 560 }, 14, 1, textDim);
        DrawTextEx(font, FormatPrice(tax).c_str(), (Vector2){ 1060, 560 }, 14, 1, textLight);

        DrawTextEx(font, "Grand Total", (Vector2){ 760, 585 }, 20, 1, textLight);
        DrawTextEx(font, FormatPrice(finalTotal).c_str(), (Vector2){ 1040, 585 }, 22, 1, success);

        // Checkout Button
        Rectangle checkoutBtn = { 760, 625, 360, 42 };
        bool isHoverCheckout = CheckCollisionPointRec(mousePos, checkoutBtn);
        Color btnCol = cart.empty() ? cardBg : (isHoverCheckout ? success : primary);
        DrawRectangleRounded(checkoutBtn, 0.25f, 6, btnCol);
        DrawTextEx(font, "PAY & PRINT INVOICE", (Vector2){ checkoutBtn.x + 95, checkoutBtn.y + 12 }, 16, 1, textLight);

        // POPUP MODAL (Invoice Paid Screen)
        if (showCheckoutModal) {
            DrawRectangle(0, 0, screenWidth, screenHeight, (Color){ 0, 0, 0, 180 });

            Rectangle modal = { 420, 210, 360, 280 };
            DrawRectangleRounded(modal, 0.08f, 8, panelBg);

            DrawTextEx(font, "Payment Successful!", (Vector2){ 480, 240 }, 22, 1, success);
            DrawTextEx(font, "Order #NV-2024 has been paid.", (Vector2){ 475, 280 }, 15, 1, textLight);

            std::string totalMsg = "Total Paid: " + FormatPrice(lastOrderTotal);
            DrawTextEx(font, totalMsg.c_str(), (Vector2){ 515, 330 }, 22, 1, success);

            Rectangle okBtn = { 500, 400, 200, 42 };
            DrawRectangleRounded(okBtn, 0.25f, 6, primary);
            DrawTextEx(font, "Start Next Order", (Vector2){ okBtn.x + 35, okBtn.y + 12 }, 15, 1, textLight);
        }

        EndDrawing();
    }

    // Unload & Cleanup
    UnloadFont(font);
    CloseWindow();

    return 0;
}