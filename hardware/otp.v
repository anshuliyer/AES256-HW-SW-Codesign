module otp_controller(input wire [2:0]ctrl,output wire sbit);
reg [7:0]otp=8'b00000011;
reg sreg;
always@(*)begin
sreg=otp[ctrl];
end
assign sbit = sreg;
endmodule