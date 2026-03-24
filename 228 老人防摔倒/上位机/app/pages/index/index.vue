<template>
	<view class="container">
		<!-- 健康监测数据卡片 -->
		<view class="env-data-card">
			<view class="card-title">👴 老人健康监测</view>
			<view class="env-grid">
				<!-- 心率 -->
				<view class="env-item">
					<view class="env-label">心率</view>
					<view class="env-value">{{ x1 }} bpm</view>
				</view>
				<!-- 血氧 -->
				<view class="env-item">
					<view class="env-label">血氧</view>
					<view class="env-value">{{ o1 }}%</view>
				</view>
				<!-- 步数（超出上限时高亮） -->
				<view class="env-item" :class="{ 'exceed-limit': b1 > b2 }">
					<view class="env-label">步数</view>
					<view class="env-value">{{ b1 }} 步</view>
					<view class="env-status" v-if="b1 > b2">今日步数已达上限</view>
				</view>
				<!-- 步数上限 -->
				<view class="env-item">
					<view class="env-label">步数上限</view>
					<view class="env-value">{{ b2 }} 步</view>
				</view>
				<!-- 摔倒状态（摔倒时高亮） -->
				<view class="env-item" :class="{ 'exceed-limit': f1 === 1 }">
					<view class="env-label">摔倒状态</view>
					<view class="env-value">{{ f1 === 1 ? '摔倒' : '正常' }}</view>
					<view class="env-status" v-if="f1 === 1">老人摔倒了</view>
				</view>
				<!-- 报警状态（报警时高亮） -->
				<view class="env-item" :class="{ 'exceed-limit': w1 === 1 }">
					<view class="env-label">报警状态</view>
					<view class="env-value">{{ w1 === 1 ? '报警' : '正常' }}</view>
					<view class="env-status" v-if="w1 === 1">老人一键报警</view>
				</view>
			</view>
		</view>
		
		<!-- 步数上限设置区域 -->
		<view class="threshold-area">
			<view class="section-title">⚙️ 步数上限设置</view>
			<view class="threshold-form">
				<view class="input-group">
					<text class="input-label">步数上限 (步)</text>
					<input class="input-field" type="number" v-model="stepUpperLimit" :placeholder="'当前: ' + b2" />
				</view>
				<button class="submit-btn" @click="setStepLimit" :disabled="isSettingStepLimit">
					{{ isSettingStepLimit ? '设置中...' : '设置步数上限' }}
				</button>
			</view>
		</view>
		
		<!-- 手动刷新按钮 -->
		<view class="refresh-area">
			<button class="refresh-btn" @click="manualRefresh" :disabled="isRefreshing">
				{{ isRefreshing ? '刷新中...' : '刷新数据' }}
			</button>
		</view>
		
		<view class="last-update">
			<text>最后更新: {{ lastUpdateTime }}</text>
		</view>
	</view>
</template>

<script>
	export default {
		data() {
			return {
				// 从OneNET获取的数据
				x1: 0,        // 心率
				o1: 0,        // 血氧
				b1: 0,        // 步数
				b2: 0,        // 步数上限
				f1: 0,        // 摔倒标志 (0正常 1摔倒)
				w1: 0,        // 报警标志 (0正常 1报警)
				
				// 步数上限输入
				stepUpperLimit: '',
				
				// OneNET认证信息 (已替换)
				token: 'version=2018-10-31&res=products%2F36B4kG6YaL%2Fdevices%2Fd1&et=1864454971&method=md5&sign=%2FoYm%2Fr8ht9E%2BHPkcJWdCrg%3D%3D',
				
				lastUpdateTime: '--',      // 最后更新时间
				intervalId: null,           // 定时器ID
				isSettingStepLimit: false,  // 防止重复设置
				isRefreshing: false,        // 防止重复刷新
				isPageShow: true             // 页面是否显示（控制轮询）
			}
		},
		onShow() {
			this.isPageShow = true;
			this.startPolling();           // 启动轮询
		},
		onHide() {
			this.isPageShow = false;
			this.stopPolling();            // 停止轮询
		},
		methods: {
			// 开始轮询数据
			startPolling() {
				this.stopPolling(); // 清除之前的定时器
				if (this.isPageShow) {
					this.fetchDeviceData(); // 立即请求一次
					this.intervalId = setInterval(() => {
						this.fetchDeviceData();
					}, 3000);
				}
			},
			// 停止轮询
			stopPolling() {
				if (this.intervalId) {
					clearInterval(this.intervalId);
					this.intervalId = null;
				}
			},
			
			// 从OneNET获取设备属性
			fetchDeviceData() {
				uni.request({
					url: 'https://iot-api.heclouds.com/thingmodel/query-device-property',
					method: 'GET',
					data: {
						product_id: '36B4kG6YaL',   // 新产品ID
						device_name: 'd1'            // 设备名称
					},
					header: {
						'authorization': this.token
					},
					success: (res) => {
						if (res.statusCode === 200 && res.data && res.data.data) {
							const properties = res.data.data;
							
							// 辅助函数：查找属性并转换为整数，若不存在则保留原值
							const updateProp = (key, identifier) => {
								const item = properties.find(p => p.identifier === identifier);
								if (item && item.value !== undefined) {
									this[key] = parseInt(item.value, 10);
								}
								// 如果没返回，不更新，保持之前的值
							};
							
							updateProp('x1', 'x1');
							updateProp('o1', 'o1');
							updateProp('b1', 'b1');
							updateProp('b2', 'b2');
							updateProp('f1', 'f1');
							updateProp('w1', 'w1');
							
							this.lastUpdateTime = this.formatTime(new Date());
						}
					},
					fail: (err) => {
						console.error('获取设备数据失败:', err);
					},
					complete: () => {
						// 手动刷新标记复位
						this.isRefreshing = false;
					}
				});
			},
			
			// 设置步数上限 (b2)
			setStepLimit() {
				if (this.isSettingStepLimit) return;
				
				// 验证输入
				if (!this.stepUpperLimit || this.stepUpperLimit.trim() === '') {
					uni.showToast({
						title: '请输入步数上限',
						icon: 'none',
						duration: 2000
					});
					return;
				}
				
				const parsed = parseInt(this.stepUpperLimit, 10);
				if (isNaN(parsed) || parsed < 0) {
					uni.showToast({
						title: '请输入有效的正整数',
						icon: 'none',
						duration: 2000
					});
					return;
				}
				
				this.isSettingStepLimit = true;
				// 设置期间暂停自动刷新，避免干扰
				this.stopPolling();
				
				uni.showLoading({
					title: '设置中...',
					mask: true
				});
				
				const requestData = {
					product_id: '36B4kG6YaL',
					device_name: 'd1',
					params: {
						b2: parsed
					}
				};
				
				uni.request({
					url: 'https://iot-api.heclouds.com/thingmodel/set-device-property',
					method: 'POST',
					data: requestData,
					header: {
						'authorization': this.token,
						'Content-Type': 'application/json'
					},
					success: (res) => {
						// 只要HTTP成功即认为指令下发成功（OneNET异步生效）
						uni.showToast({
							title: '设置已发送',
							icon: 'success',
							duration: 2000
						});
						
						// 更新本地显示的上限值，提升用户体验
						this.b2 = parsed;
						this.stepUpperLimit = '';    // 清空输入框
						this.lastUpdateTime = this.formatTime(new Date());
					},
					fail: (err) => {
						uni.showToast({
							title: '网络错误',
							icon: 'none',
							duration: 2000
						});
					},
					complete: () => {
						this.isSettingStepLimit = false;
						uni.hideLoading();
						// 恢复轮询（如果页面还在显示）
						this.startPolling();
					}
				});
			},
			
			// 手动刷新数据
			manualRefresh() {
				this.isRefreshing = true;
				this.fetchDeviceData();
			},
			
			// 格式化时间为 HH:MM:SS
			formatTime(date) {
				const hours = date.getHours().toString().padStart(2, '0');
				const minutes = date.getMinutes().toString().padStart(2, '0');
				const seconds = date.getSeconds().toString().padStart(2, '0');
				return `${hours}:${minutes}:${seconds}`;
			}
		}
	}
</script>

<style>
	.container {
		display: flex;
		flex-direction: column;
		align-items: center;
		background-color: #f5f5f5;
		padding: 40rpx;
		min-height: 100vh;
	}
	
	.env-data-card {
		width: 100%;
		border-radius: 20rpx;
		background-color: #ffffff;
		box-shadow: 0 10rpx 30rpx rgba(0, 0, 0, 0.1);
		padding: 40rpx;
		margin-bottom: 40rpx;
	}
	
	.card-title {
		font-size: 36rpx;
		font-weight: bold;
		color: #333;
		margin-bottom: 30rpx;
		text-align: center;
	}
	
	.env-grid {
		display: grid;
		grid-template-columns: repeat(2, 1fr);
		gap: 30rpx;
	}
	
	.env-item {
		display: flex;
		flex-direction: column;
		align-items: center;
		padding: 30rpx 20rpx;
		border-radius: 15rpx;
		background-color: #f9f9f9;
		position: relative;
		border: 2rpx solid transparent;
		transition: all 0.3s;
	}
	
	.env-item.exceed-limit {
		border-color: #e64340;
		background-color: #ffeaea;
	}
	
	.env-label {
		font-size: 28rpx;
		color: #666;
		margin-bottom: 15rpx;
	}
	
	.env-value {
		font-size: 36rpx;
		font-weight: bold;
		color: #333;
	}
	
	.env-status {
		position: absolute;
		top: 10rpx;
		right: 10rpx;
		font-size: 20rpx;
		color: #e64340;
		background-color: #ffeaea;
		padding: 5rpx 10rpx;
		border-radius: 10rpx;
		white-space: nowrap;
	}
	
	.threshold-area {
		width: 100%;
		border-radius: 20rpx;
		background-color: #ffffff;
		box-shadow: 0 10rpx 30rpx rgba(0, 0, 0, 0.1);
		padding: 40rpx;
		margin-bottom: 40rpx;
	}
	
	.section-title {
		font-size: 36rpx;
		font-weight: bold;
		color: #333;
		margin-bottom: 30rpx;
		text-align: center;
	}
	
	.threshold-form {
		display: flex;
		flex-direction: column;
		gap: 30rpx;
	}
	
	.input-group {
		display: flex;
		flex-direction: column;
	}
	
	.input-label {
		font-size: 30rpx;
		color: #333;
		margin-bottom: 15rpx;
	}
	
	.input-field {
		height: 80rpx;
		border: 1px solid #ddd;
		border-radius: 10rpx;
		padding: 0 20rpx;
		font-size: 28rpx;
	}
	
	.submit-btn {
		height: 90rpx;
		border-radius: 45rpx;
		font-size: 36rpx;
		font-weight: bold;
		color: #fff;
		background: linear-gradient(45deg, #2b9939, #4caf50);
		display: flex;
		justify-content: center;
		align-items: center;
		margin-top: 20rpx;
		box-shadow: 0 10rpx 20rpx rgba(0, 0, 0, 0.2);
		transition: all 0.3s;
		border: none;
	}
	
	.submit-btn:active {
		transform: scale(0.98);
		box-shadow: 0 5rpx 10rpx rgba(0, 0, 0, 0.2);
	}
	
	.submit-btn[disabled] {
		background: #cccccc;
		box-shadow: none;
	}
	
	.refresh-area {
		width: 100%;
		margin-bottom: 40rpx;
	}
	
	.refresh-btn {
		width: 100%;
		height: 90rpx;
		border-radius: 45rpx;
		font-size: 36rpx;
		font-weight: bold;
		color: #fff;
		background: linear-gradient(45deg, #007AFF, #5ac8fa);
		display: flex;
		justify-content: center;
		align-items: center;
		box-shadow: 0 10rpx 20rpx rgba(0, 0, 0, 0.2);
		transition: all 0.3s;
		border: none;
	}
	
	.refresh-btn:active {
		transform: scale(0.98);
		box-shadow: 0 5rpx 10rpx rgba(0, 0, 0, 0.2);
	}
	
	.refresh-btn[disabled] {
		background: #cccccc;
		box-shadow: none;
	}
	
	.last-update {
		margin-top: 20rpx;
		font-size: 28rpx;
		color: #888;
	}
</style>
