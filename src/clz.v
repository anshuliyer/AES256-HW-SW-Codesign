module clz(input wire [7:0]in, output wire [3:0]out);
reg [3:0]temp;
reg [7:0] mask;
reg done;
integer i;

always@(*) begin
temp=0;
mask=1;
done=0;
for(i=7;(i>=0);i=i-1) begin
if ((in[i] == 1'b0)&&(done!=1)) begin
    temp = temp + 1;
end else begin
    done = 1;
end
end
end
assign out=temp;
endmodule