// ESP Boy - small case: 1.8" TFT + ESP32 (HW-394, 30 pins) + SD module + 8 6x6 tactile buttons with printed caps
// Fully parametric. MEASURE your own modules and adjust the variables below.
// Parts: front, plate (button plate), back, caps, ring (clamp ring), screw (optional printed M3), screws (6x), all
// Export one part:  openscad -D 'part="front"' -o esp-boy-front.stl esp-boy-case.scad
part = "all";
$fn = 48;

W = 136; H = 66; R = 7; T = 2.4;                 // outer size, corner radius, wall
// ---- 6x6 tactile buttons ----
sw_body = 3.5; sw_act = 1.5;                     // body / actuator (6x6x5). For 6x6x4.3 switches: sw_body=2.8
fl = 1.2; trav = 0.8; pt = 1.6;                  // cap flange, cap travel, plate thickness
z0 = T + fl + sw_act + sw_body;                  // height of the plate's underside
Df = z0 + pt + 1.8;                              // front depth
Db = 20;                                         // back depth (room for wires)
tl = Df - (z0 + pt);                             // ring height: fills the gap between plate and rim
// ---- modules (MEASURE and adjust) ----
tft_w = 55; tft_h = 36; ty = 5;                  // TFT PCB (landscape), Y position
win_w = 36; win_h = 29;                          // visible window
win_dx = -2.5;                                   // window offset toward the pin side (left)
esp_w = 53; esp_h = 28;                        // ESP32 (USB-C at the left end)
sd_w = 27;  sd_h = 18;                           // SD module (card slot facing right)
rail = 2.5;                                      // height of module rails

module rbox(w, h, d, r) linear_extrude(d) offset(r) square([w-2*r, h-2*r], center=true);
module sq(w, h, z0_, z1_) translate([-w/2, -h/2, z0_]) cube([w, h, z1_-z0_]);
module shell(d) difference() {
  rbox(W, H, d, R);
  translate([0,0,T]) rbox(W-2*T, H-2*T, d, R-T);
}
posts = [[W/2-8, H/2-8], [-(W/2-8), H/2-8], [W/2-8, -(H/2-8)], [-(W/2-8), -(H/2-8)]];

// buttons: [x, y, type]  type 0 = large (cap 9 mm), 1 = small (cap 7.6 mm)
btns = [[-48,15,0],[-48,-7,0],[-59,4,0],[-37,4,0],   // D-pad (inside view: x is mirrored when seen from the front)
        [58,9,0],[44,-3,0],                           // A, B
        [-9,-24,1],[9,-24,1]];                        // Select, Start
function hd(t)  = t==0 ? 9   : 7.6;   // cap diameter
function sdm(t) = t==0 ? 6   : 5;     // stem
function fdm(t) = t==0 ? 8.2 : 6.8;   // flange length (bar)
function fw(t)  = t==0 ? 4   : 3.4;   // flange width (bar)

module front() difference() {
  union() {
    shell(Df);
    for (p = posts) translate([p[0], p[1], T]) cylinder(d=7, h=Df-T);
    // ledge for the plate
    translate([0,0,z0-1.2]) difference() {
      rbox(W-2*T+0.02, H-2*T+0.02, 1.2, R-T);
      translate([0,0,-1]) rbox(W-2*T-3.2, H-2*T-3.2, 3.4, R-T-1.6);
    }
    // TFT frame
    translate([0, ty, T]) difference() { sq(tft_w+4, tft_h+4, 0, 4); sq(tft_w+0.6, tft_h+0.6, -1, 5); }
  }
  for (p = posts) translate([p[0], p[1], Df-9]) cylinder(d=2.6, h=10);   // M3 screw (cuts its own thread)
  translate([win_dx, ty, -1]) sq(win_w, win_h, 0, T+2);                 // window
  for (b = btns) translate([b[0], b[1], -1]) {            // hole + slot (bayonet)
    cylinder(d=sdm(b[2])+0.4, h=T+2);
    sq(fdm(b[2])+0.4, fw(b[2])+0.4, 0, T+2);
  }
}

module plate() difference() {
  rbox(W-2*T-0.5, H-2*T-0.5, pt, R-T-0.25);
  translate([0, ty, -1]) sq(tft_w+6, tft_h+6, 0, pt+2);
  for (p = posts) translate([p[0], p[1], -1]) cylinder(d=7.6, h=pt+2);
  for (b = btns) for (sx=[-1,1]) for (sy=[-1,1])
    translate([b[0]+sx*3.25, b[1]+sy*2.25, -1]) cylinder(d=1.3, h=pt+2);   // switch legs
}

ex = -W/2 + T + 0.3 + esp_w/2;  ey = 0;
sx_ = W/2 - T - 0.3 - sd_w/2;   sy_ = 0;

module back() difference() {
  union() {
    shell(Db);
    for (p = posts) translate([p[0], p[1], T]) cylinder(d=7, h=Db-T);
    // ESP32 rails
    for (s=[-1,1]) translate([ex, ey+s*(esp_h/2-1.5), T]) sq(esp_w, 3, 0, rail);
    translate([ex+esp_w/2+1, ey, T]) sq(2, 12, 0, rail+4);
    // SD module rails
    for (s=[-1,1]) translate([sx_, sy_+s*(sd_h/2-1.5), T]) sq(sd_w, 3, 0, rail);
    translate([sx_-sd_w/2-1, sy_, T]) sq(2, 10, 0, rail+4);
  }
  for (p = posts) translate([p[0], p[1], -1]) cylinder(d=3.4, h=Db+2);
  translate([-W/2-1, ey-8, T+rail+3.2-4.5]) cube([T+2, 16, 9]);       // USB-C
  translate([W/2-T-1, sy_-7, T+rail+3-2.5]) cube([T+2, 14, 5]);       // SD slot
}

module cap(t) {
  hd_ = hd(t); sd_ = sdm(t); fd_ = fdm(t);
  cylinder(d1=hd_-1, d2=hd_, h=0.6);
  translate([0,0,0.6]) cylinder(d=hd_, h=1.2);
  translate([0,0,1.8]) cylinder(d1=hd_, d2=hd_-0.8, h=0.4);
  translate([0,0,2.2]) cylinder(d=sd_, h=T+trav);
  translate([0,0,2.2+T+trav]) sq(fd_, fw(t), 0, fl);   // flange = bar, insert through the slot and rotate 90 degrees
}
module caps() { for (i=[0:5]) translate([i*12, 0, 0]) cap(0); for (i=[0:1]) translate([i*10, 14, 0]) cap(1); }

// printed M3 screw (temporary): 1 mm pitch thread, screws into the 2.6 mm hole in the front posts
sc_len = 27; sc_pitch = 1.0;
module screw() {
  difference() {
    union() {
      cylinder(d1=5, d2=6, h=0.6); translate([0,0,0.6]) cylinder(d=6, h=1.4);   // head
      translate([0,0,2]) intersection() {
        linear_extrude(height=sc_len, twist=-360*sc_len/sc_pitch, slices=sc_len*16, convexity=10)
          translate([0.2,0]) circle(d=2.6, $fn=24);
        union() { cylinder(d=3.2, h=sc_len-1.0); translate([0,0,sc_len-1.0]) cylinder(d1=3.2, d2=1.8, h=1.0); }
      }
    }
    translate([-0.5,-2.6,1.0]) cube([1.0,5.2,2]);                                // screwdriver slot
  }
}
module screws() { for (i=[0:5]) translate([i*8, 0, 0]) screw(); }

// loose ring: sits in the front on top of the plate, between walls and posts (goes around the posts); the back presses on it
// This replaces the thin lip that earlier versions had on the back (it snapped off).
rt = 1.6;                                        // ring thickness
module rr2d(w, h, r) offset(r=r) square([w-2*r, h-2*r], center=true);
module ring_region() difference() {
  rr2d(W-2*T-0.4, H-2*T-0.4, R-T-0.2);
  for (p = posts) translate([p[0], p[1]]) circle(d=7.8);
}
fl_t = 0.6;                                      // flange thickness (between the two halves)
module ring() {
  linear_extrude(tl) difference() { ring_region(); offset(delta=-rt) ring_region(); }
  // flange clamped by the rim of the back: the ring can no longer fall toward the back
  translate([0,0,tl]) linear_extrude(fl_t) union() {
    difference() { ring_region(); offset(delta=-rt) ring_region(); }
    difference() { rr2d(W-1.6, H-1.6, R-0.8); rr2d(W-2*T-1.0, H-2*T-1.0, R-T-0.5); }
  }
}

if (part=="ring") ring();
else if (part=="screw") screw();
else if (part=="screws") screws();
else if (part=="front") front();
else if (part=="plate") plate();
else if (part=="back") back();
else if (part=="caps") caps();
else { front(); translate([W+10,0,0]) plate(); translate([0,H+10,0]) back(); translate([W+10,H+10,0]) caps(); translate([0,2*(H+10),0]) ring(); }
