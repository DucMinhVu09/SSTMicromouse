# Thư viện CAD của VN34

[models.json](models.json) ghi đường dẫn nguồn, tên tệp và SHA-256. Giữ nguyên tọa độ và đơn vị của các tệp đầu vào. Mọi thao tác xoay, dịch và chọn khối được thực hiện khi dựng cụm lắp.

| Cụm | Tệp | Nguồn và giấy phép |
|---|---|---|
| N20, hộp số, encoder và gá tiêu chuẩn | [motor_encoder_covered.STEP](UKMARS/motor_encoder_covered.STEP) | [UK Micromouse and Robotics Society](https://github.com/ukmars/ukmarsbot/tree/b94559ebbc1cfe53af20a1645d8d2ae4084239d6/ecad/kicad/libraries/3D-models), [MIT](UKMARS/LICENSE) |
| Mạch công suất | [TB6612FNG-module.step](UKMARS/TB6612FNG-module.step) | UKMARS, MIT |
| S1, S2 | [Công tắc trượt](UKMARS/MINI-SPDT-SW.step), [nút nhấn](UKMARS/tactile_switch_6x6x7.step) | UKMARS, MIT |
| Vi điều khiển | [Nano-Rev3_0.step](FreeCAD/Nano-Rev3_0.step) | [FreeCAD-library, đóng góp của Charles Fox](https://github.com/FreeCAD/FreeCAD-library/commit/2be7a39a67d06c91b245f0489187e57bbc7f40ba), [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/) theo [thư viện](https://github.com/FreeCAD/FreeCAD-library#license) |
| Pin 9 V | [PP3.FCStd](FreeCAD/PP3.FCStd) và [PP3.step](FreeCAD/PP3.step) | [Baterry 9 volts](https://github.com/FreeCAD/FreeCAD-library/blob/abe9eaf5243196137c68b25dda740b30dae6a423/Electrical%20Parts/Batteries/Baterry%209%20volts.FCStd) của Manuel Alejandro Alvarez Vargas. [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) theo thuộc tính tài liệu. Tệp FCStd được đổi tên, tệp STEP xuất từ khối Pocket003. |
| Vỏ linh kiện, cảm biến và hàng chân | [KiCad](KiCad/) | [KiCad 3D packages](https://gitlab.com/kicad/libraries/kicad-packages3D), [CC BY-SA 4.0 và điều khoản ngoại lệ](KiCad/LICENSE.md). Tác giả từng tệp nằm trong phần HEADER. |

Mã linh kiện điện trong BOM dùng để chọn linh kiện. Mẫu CAD dùng để kiểm tra vị trí và khoảng hở. Thư viện mô tả kiểu vỏ, không xác nhận thông số điện, phiên bản bo bán tại Việt Nam hay tỷ số truyền của từng lô động cơ.
